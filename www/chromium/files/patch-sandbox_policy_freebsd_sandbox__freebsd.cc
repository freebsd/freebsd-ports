--- sandbox/policy/freebsd/sandbox_freebsd.cc.orig	2026-12-22 13:31:19 UTC
+++ sandbox/policy/freebsd/sandbox_freebsd.cc
@@ -0,0 +1,332 @@
+// Copyright (c) 2012 The Chromium Authors. All rights reserved.
+// Use of this source code is governed by a BSD-style license that can be
+// found in the LICENSE file.
+
+#include "sandbox/policy/freebsd/sandbox_freebsd.h"
+
+#include <sys/param.h>
+#include <sys/types.h>
+
+#include <sys/resource.h>
+#include <sys/stat.h>
+#include <sys/time.h>
+
+#include <dlfcn.h>
+#include <fcntl.h>
+#include <stdint.h>
+#include <string.h>
+#include <unistd.h>
+
+extern "C" {
+#define WITH_CASPER
+#include <capsicum_helpers.h>
+#include <casper/cap_sysctl.h>
+}
+
+#include <limits>
+#include <memory>
+#include <string>
+#include <vector>
+
+#include "base/command_line.h"
+#include "base/debug/stack_trace.h"
+#include "base/environment.h"
+#include "base/feature_list.h"
+#include "base/files/file_path.h"
+#include "base/files/file_util.h"
+#include "base/logging.h"
+#include "base/memory/singleton.h"
+#include "base/nix/mime_util_xdg.h"
+#include "base/nix/xdg_util.h"
+#include "base/path_service.h"
+#include "base/posix/eintr_wrapper.h"
+#include "base/strings/string_number_conversions.h"
+#include "base/system/sys_info.h"
+#include "base/threading/thread.h"
+#include "base/time/time.h"
+#include "build/build_config.h"
+#include "crypto/crypto_buildflags.h"
+#include "sandbox/constants.h"
+#include "sandbox/linux/services/credentials.h"
+#include "sandbox/linux/services/namespace_sandbox.h"
+#include "sandbox/linux/services/proc_util.h"
+#include "sandbox/linux/services/resource_limits.h"
+#include "sandbox/linux/services/thread_helpers.h"
+#include "sandbox/linux/syscall_broker/broker_command.h"
+#include "sandbox/linux/syscall_broker/broker_process.h"
+#include "sandbox/policy/mojom/sandbox.mojom.h"
+#include "sandbox/policy/sandbox_type.h"
+#include "sandbox/policy/sandbox.h"
+#include "sandbox/policy/switches.h"
+#include "sandbox/sandbox_buildflags.h"
+
+#if BUILDFLAG(USING_SANITIZER)
+#include <sanitizer/common_interface_defs.h>
+#endif
+
+#include "interceptors.h"
+
+namespace sandbox {
+namespace policy {
+
+namespace {
+
+// Sandbox types that are confined with Capsicum. All other process types
+// keep running unconfined.
+bool HasCapsicumPolicy(sandbox::mojom::Sandbox sandbox_type) {
+  switch (sandbox_type) {
+    case sandbox::mojom::Sandbox::kPrintCompositor:
+    case sandbox::mojom::Sandbox::kRenderer:
+    case sandbox::mojom::Sandbox::kService:
+    case sandbox::mojom::Sandbox::kUtility:
+      return true;
+    default:
+      return false;
+  }
+}
+
+cap_channel_t* OpenCapSysctlChannel() {
+  cap_channel_t* casper = cap_init();
+  if (casper == nullptr) {
+    PLOG(FATAL) << "cap_init failed";
+  }
+
+  cap_channel_t* chan = cap_service_open(casper, "system.sysctl");
+  if (chan == nullptr) {
+    PLOG(FATAL) << "cap_service_open(system.sysctl) failed";
+  }
+
+  cap_close(casper);
+
+  return chan;
+}
+
+}  // namespace
+
+SandboxLinux::SandboxLinux()
+    : pre_initialized_(false),
+      initialize_sandbox_ran_(false) {
+}
+
+SandboxLinux::~SandboxLinux() {
+  if (pre_initialized_) {
+    CHECK(initialize_sandbox_ran_);
+  }
+}
+
+SandboxLinux* SandboxLinux::GetInstance() {
+  SandboxLinux* instance = base::Singleton<SandboxLinux>::get();
+  CHECK(instance);
+  return instance;
+}
+
+void SandboxLinux::StopThread(base::Thread* thread) {
+  DCHECK(thread);
+  thread->Stop();
+}
+
+void SandboxLinux::PreinitializeSandbox() {
+  CHECK(!pre_initialized_);
+#if BUILDFLAG(USING_SANITIZER)
+  // Sanitizers need to open some resources before the sandbox is enabled.
+  // This should not fork, not launch threads, not open a directory.
+  __sanitizer_sandbox_on_notify(sanitizer_args());
+  sanitizer_args_.reset();
+#endif
+  pre_initialized_ = true;
+}
+
+bool SandboxLinux::InitializeSandbox(sandbox::mojom::Sandbox sandbox_type,
+                                     SandboxLinux::PreSandboxHook hook,
+                                     const Options& options) {
+  DCHECK(!initialize_sandbox_ran_);
+  initialize_sandbox_ran_ = true;
+
+  base::CommandLine* command_line = base::CommandLine::ForCurrentProcess();
+  const std::string process_type =
+      command_line->GetSwitchValueASCII(switches::kProcessType);
+
+  if (command_line->HasSwitch(switches::kNoSandbox))
+    return true;
+
+  // Only one thread is running, pre-initialize if not already done.
+  if (!pre_initialized_)
+    PreinitializeSandbox();
+
+  // Attempt to limit the future size of the address space of the process.
+  int error = 0;
+  const bool limited_as = LimitAddressSpace(&error);
+  if (error) {
+    // Restore errno. Internally to |LimitAddressSpace|, the errno due to
+    // setrlimit may be lost.
+    errno = error;
+    PCHECK(limited_as);
+  }
+
+  if (hook)
+    CHECK(std::move(hook).Run(options));
+
+  if (!HasCapsicumPolicy(sandbox_type))
+    return true;
+
+  VLOG(1) << "Setting up Capsicum sandbox for " << process_type
+    << " (" << sandbox_type << ")" << " process";
+
+  sandbox_use_vlog();
+
+  // Processes forked by the zygote already got their channel from it.
+  if (!sandbox_has_cap_sysctl_channel()) {
+    sandbox_set_cap_sysctl_channel(OpenCapSysctlChannel());
+  }
+
+  auto env = base::Environment::Create();
+
+  if (sandbox_type == sandbox::mojom::Sandbox::kRenderer) {
+
+    base::FilePath cache_dir;
+    CHECK(base::PathService::Get(base::DIR_CACHE, &cache_dir));
+
+    auto conf_dir = base::nix::GetXDGDirectory(env.get(),
+      base::nix::kXdgConfigHomeEnvVar, base::nix::kDotConfigDir);
+
+    auto data_dir = base::nix::GetXDGDataWriteLocation(env.get());
+
+    auto localbase = base::FilePath("/usr/local");
+
+    cap_rights_t rights;
+    for (const auto& path : base::nix::GetXDGDataSearchLocations(env.get())) {
+      sandbox_open_file(path.Append("mime/mime.cache"),
+        cap_rights_init(&rights, CAP_FCNTL, CAP_FSTATAT, CAP_PREAD));
+    }
+
+    // Fontconfig
+    cap_rights_init(&rights, CAP_FCNTL, CAP_FSTATAT, CAP_READ);
+    sandbox_open_dir(conf_dir .Append("fontconfig"),  &rights);
+    sandbox_open_dir(data_dir .Append("fonts"),       &rights);
+    sandbox_open_dir(localbase.Append("etc/fonts"),   &rights);
+    sandbox_open_dir(localbase.Append("share/fonts"), &rights);
+
+    sandbox_open_dir(base::FilePath("/var/db/fontconfig"),
+      cap_rights_init(&rights, CAP_FSTATAT, CAP_MMAP_R));
+
+    base::CreateDirectory(cache_dir.Append("fontconfig"));
+
+    sandbox_open_dir(cache_dir.Append("fontconfig"),
+      cap_rights_init(&rights, CAP_FSTATAT, CAP_MMAP_R));
+  }
+
+  // thread_uw_init in libthr
+  dlopen("/lib/libgcc_s.so.1", RTLD_LAZY);
+
+  // Just in case we somehow missed /home -> /usr/home.
+  if (auto home = env->GetVar("HOME")) {
+    sandbox_scan_for_symlinks(base::FilePath(*home));
+  }
+
+  sandbox_set_cwd();
+
+  sandbox_with_cap_sysctl_channel([](cap_channel_t* cap_sysctl_chan) {
+
+    cap_sysctl_limit_t* limit = cap_sysctl_limit_init(cap_sysctl_chan);
+
+    cap_sysctl_limit_name(limit, "hw.machine",      CAP_SYSCTL_READ);
+    cap_sysctl_limit_name(limit, "hw.ncpu",         CAP_SYSCTL_READ);
+    cap_sysctl_limit_name(limit, "hw.realmem",      CAP_SYSCTL_READ);
+    cap_sysctl_limit_name(limit, "kern.hostname",   CAP_SYSCTL_READ);
+    cap_sysctl_limit_name(limit, "kern.ipc.shmmax", CAP_SYSCTL_READ);
+    cap_sysctl_limit_name(limit, "kern.osrelease",  CAP_SYSCTL_READ);
+    cap_sysctl_limit_name(limit, "kern.ostype",     CAP_SYSCTL_READ);
+    cap_sysctl_limit_name(limit, "kern.version",    CAP_SYSCTL_READ); // uname
+
+    cap_sysctl_limit_name(limit, "vm.stats.vm",
+      CAP_SYSCTL_READ | CAP_SYSCTL_RECURSIVE);
+
+    if (cap_sysctl_limit(limit) == -1) {
+      PLOG(FATAL) << "cap_sysctl_limit failed";
+    }
+  });
+
+  caph_cache_catpages();
+  caph_cache_tzdata();
+
+  if (caph_limit_stdio() == -1) {
+    PLOG(FATAL) << "caph_limit_stdio failed";
+  }
+
+  if (caph_enter_casper() == -1) {
+    PLOG(FATAL) << "caph_enter_casper failed";
+  }
+
+  return true;
+}
+
+bool SandboxLinux::LimitAddressSpace(int* error) {
+#if !defined(ADDRESS_SANITIZER) && !defined(MEMORY_SANITIZER) && \
+    !defined(THREAD_SANITIZER) && !defined(LEAK_SANITIZER)
+  base::CommandLine* command_line = base::CommandLine::ForCurrentProcess();
+  sandbox::mojom::Sandbox sandbox_type =
+      SandboxTypeFromCommandLine(*command_line);
+  if (sandbox_type == sandbox::mojom::Sandbox::kNoSandbox) {
+    return false;
+  }
+
+  // Unfortunately, it does not appear possible to set RLIMIT_AS such that it
+  // will both (a) be high enough to support V8's and WebAssembly's address
+  // space requirements while also (b) being low enough to mitigate exploits
+  // using integer overflows that require large allocations, heap spray, or
+  // other memory-hungry attack modes.
+
+  *error = sandbox::ResourceLimits::Lower(
+      RLIMIT_DATA, static_cast<rlim_t>(sandbox::kDataSizeLimit));
+
+  // Cache the resource limit before turning on the sandbox.
+  base::SysInfo::AmountOfVirtualMemory();
+  base::SysInfo::MaxSharedMemorySize();
+
+  return *error == 0;
+#else
+  base::SysInfo::AmountOfVirtualMemory();
+  return false;
+#endif  // !defined(ADDRESS_SANITIZER) && !defined(MEMORY_SANITIZER) &&
+        // !defined(THREAD_SANITIZER) && !defined(LEAK_SANITIZER)
+}
+
+HookData ZygotePreForkHook(std::vector<std::string> args) {
+
+  static cap_channel_t* cap_sysctl_chan = nullptr;
+
+  auto child_command_line = base::CommandLine::FromArgvWithoutProgram(args);
+  auto child_sandbox_type = SandboxTypeFromCommandLine(child_command_line);
+  bool child_is_confined  = HasCapsicumPolicy(child_sandbox_type);
+
+  if (cap_sysctl_chan == nullptr && child_is_confined) {
+    VLOG(1) << "Setting up Capsicum (libcasper) services for zygote";
+    cap_sysctl_chan = OpenCapSysctlChannel();
+  }
+
+  return {
+    .parent_cap_sysctl_chan = reinterpret_cast<cap_channel_t*>(cap_sysctl_chan),
+    .child_cap_sysctl_chan  = reinterpret_cast<cap_channel_t*>(
+      child_is_confined ? cap_clone(cap_sysctl_chan) : nullptr)
+  };
+}
+
+void ZygotePostForkHook(int child_pid, const HookData& channels) {
+
+  cap_channel_t* parent_cap_sysctl_chan =
+    reinterpret_cast<cap_channel_t*>(channels.parent_cap_sysctl_chan);
+  cap_channel_t* child_cap_sysctl_chan  =
+    reinterpret_cast<cap_channel_t*>(channels.child_cap_sysctl_chan);
+
+  if (child_pid == 0) {
+    sandbox_set_cap_sysctl_channel(child_cap_sysctl_chan);
+    if (parent_cap_sysctl_chan != nullptr) {
+      cap_close(parent_cap_sysctl_chan);
+    }
+  } else if (child_cap_sysctl_chan != nullptr) {
+    cap_close(child_cap_sysctl_chan);
+  }
+}
+
+}  // namespace policy
+}  // namespace sandbox
