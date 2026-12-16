--- components/dbus/xdg/systemd.cc.orig	2026-12-02 00:03:02 UTC
+++ components/dbus/xdg/systemd.cc
@@ -33,6 +33,7 @@
 #include "base/task/thread_pool.h"
 #include "base/version_info/nix/version_extra_utils.h"
 #include "build/branding_buildflags.h"
+#include "build/build_config.h"
 #include "components/dbus/utils/name_has_owner.h"
 #include "components/dbus/utils/variant.h"
 #include "components/dbus/utils/write_value.h"
@@ -357,6 +358,10 @@ std::vector<pid_t> GetDescendantsOutsideCgroup(const b
 
 std::vector<pid_t> GetDescendantsOutsideCgroup(const base::FilePath& proc_dir,
                                                pid_t root) {
+#if BUILDFLAG(IS_BSD)
+  // There are no cgroups, so there is nothing to migrate.
+  return {};
+#else
   std::string root_cgroup;
   if (!base::ReadFileToString(
           proc_dir.Append(base::NumberToString(root)).Append("cgroup"),
@@ -397,6 +402,7 @@ std::vector<pid_t> GetDescendantsOutsideCgroup(const b
     }
   }
   return result;
+#endif
 }
 
 void SetSystemdScopeUnitNameForXdgPortal(dbus::Bus* bus,
