--- content/browser/zygote_host/zygote_host_impl_linux.cc.orig	2026-12-22 13:31:19 UTC
+++ content/browser/zygote_host/zygote_host_impl_linux.cc
@@ -24,8 +24,10 @@
 #include "build/build_config.h"
 #include "content/common/zygote/zygote_commands_linux.h"
 #include "content/common/zygote/zygote_communication_linux.h"
+#if !BUILDFLAG(IS_BSD)
 #include "content/common/zygote/zygote_handle_impl_linux.h"
 #include "content/public/common/zygote/zygote_handle.h"
+#endif
 #include "sandbox/linux/services/credentials.h"
 #include "sandbox/linux/services/namespace_sandbox.h"
 #include "sandbox/linux/suid/client/setuid_sandbox_host.h"
@@ -43,6 +45,7 @@ namespace content {
 
 namespace {
 
+#if !BUILDFLAG(IS_BSD)
 // Receive a fixed message on fd and return the sender's PID.
 // Returns true if the message received matches the expected message.
 bool ReceiveFixedMessage(int fd,
@@ -66,6 +69,7 @@ bool ReceiveFixedMessage(int fd,
     return false;
   return true;
 }
+#endif
 
 // Returns a description of the sandbox a zygote that exited prematurely with
 // |exit_code| was launched in and, if the setuid sandbox helper failed to set
@@ -86,9 +90,13 @@ ZygoteHost* ZygoteHost::GetInstance() {
 }
 
 ZygoteHostImpl::ZygoteHostImpl()
+#if !BUILDFLAG(IS_OPENBSD)
     : use_namespace_sandbox_(false),
       use_suid_sandbox_(false),
       use_suid_sandbox_for_adj_oom_score_(false),
+#else
+    :
+#endif
       sandbox_binary_(),
       zygote_pids_lock_(),
       zygote_pids_() {}
@@ -101,6 +109,7 @@ ZygoteHostImpl* ZygoteHostImpl::GetInstance() {
 }
 
 void ZygoteHostImpl::Init(const base::CommandLine& command_line) {
+#if !BUILDFLAG(IS_BSD)
   if (command_line.HasSwitch(sandbox::policy::switches::kNoSandbox)) {
     return;
   }
@@ -155,6 +164,7 @@ void ZygoteHostImpl::Init(const base::CommandLine& com
            "you can try using --"
         << sandbox::policy::switches::kNoSandbox << ".";
   }
+#endif
 }
 
 void ZygoteHostImpl::AddZygotePid(pid_t pid) {
@@ -179,6 +189,7 @@ ZygoteLaunchCompletionCallback ZygoteHostImpl::LaunchZ
     base::CommandLine* cmd_line,
     base::ScopedFD* control_fd,
     base::FileHandleMappingVector additional_remapped_fds) {
+#if !BUILDFLAG(IS_OPENBSD)
   has_zygote_ = true;
 
   int fds[2];
@@ -194,6 +205,7 @@ ZygoteLaunchCompletionCallback ZygoteHostImpl::LaunchZ
       !cmd_line->HasSwitch(sandbox::policy::switches::kNoZygoteSandbox);
 
   base::ScopedFD dummy_fd;
+#if !BUILDFLAG(IS_FREEBSD)
   if (is_sandboxed_zygote && use_suid_sandbox_) {
     std::unique_ptr<sandbox::SetuidSandboxHost> sandbox_host(
         sandbox::SetuidSandboxHost::Create());
@@ -201,17 +213,23 @@ ZygoteLaunchCompletionCallback ZygoteHostImpl::LaunchZ
     sandbox_host->SetupLaunchOptions(&options, &dummy_fd);
     sandbox_host->SetupLaunchEnvironment();
   }
+#endif
 
   base::Process process =
+#if !BUILDFLAG(IS_FREEBSD)
       (is_sandboxed_zygote && use_namespace_sandbox_)
           ? sandbox::NamespaceSandbox::LaunchProcess(*cmd_line, options)
           : base::LaunchProcess(*cmd_line, options);
+#else
+      base::LaunchProcess(*cmd_line, options);
+#endif
   CHECK(process.IsValid()) << "Failed to launch zygote process";
 
   dummy_fd.reset();
   close(fds[1]);
   control_fd->reset(fds[0]);
 
+#if !BUILDFLAG(IS_FREEBSD)
   if (is_sandboxed_zygote && (use_namespace_sandbox_ || use_suid_sandbox_)) {
     // Finding out the zygote's pid means waiting for it to start up. Put that
     // off until the zygote is needed so that it starts up in parallel with the
@@ -220,14 +238,20 @@ ZygoteLaunchCompletionCallback ZygoteHostImpl::LaunchZ
     return base::BindOnce(&ZygoteHostImpl::FinishSandboxedZygoteLaunch,
                           base::Unretained(this), std::move(process), fds[0]);
   }
+#endif
 
   const pid_t pid = process.Pid();
   AddZygotePid(pid);
   return base::BindOnce([](pid_t pid) { return pid; }, pid);
+#else
+  const pid_t pid = getpid();
+  return base::BindOnce([](pid_t pid) { return pid; }, pid);
+#endif
 }
 
 pid_t ZygoteHostImpl::FinishSandboxedZygoteLaunch(base::Process process,
                                                   int control_fd) {
+#if !BUILDFLAG(IS_BSD)
   // The namespace and SUID sandbox will execute the zygote in a new
   // PID namespace, and the main zygote process will then fork from
   // there. Watch now our elaborate dance to find and validate the
@@ -282,9 +306,12 @@ pid_t ZygoteHostImpl::FinishSandboxedZygoteLaunch(base
 
   AddZygotePid(real_pid);
   return real_pid;
+#else
+  return getpid();
+#endif
 }
 
-#if !BUILDFLAG(IS_OPENBSD)
+#if !BUILDFLAG(IS_BSD)
 void ZygoteHostImpl::AdjustRendererOOMScore(base::ProcessHandle pid,
                                             int score) {
   // 1) You can't change the oom_score_adj of a non-dumpable process
