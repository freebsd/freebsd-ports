--- components/dbus/xdg/systemd.cc.orig	2026-12-22 13:31:19 UTC
+++ components/dbus/xdg/systemd.cc
@@ -357,6 +357,9 @@ std::string EscapeSystemdUnitName(std::string_view nam
 
 std::vector<pid_t> GetDescendantsOutsideCgroup(const base::FilePath& proc_dir,
                                                pid_t root) {
+#if BUILDFLAG(IS_BSD)
+  return {};
+#else
   std::string root_cgroup;
   if (!base::ReadFileToString(
           proc_dir.Append(base::NumberToString(root)).Append("cgroup"),
@@ -397,6 +400,7 @@ std::vector<pid_t> GetDescendantsOutsideCgroup(const b
     }
   }
   return result;
+#endif
 }
 
 void SetSystemdScopeUnitNameForXdgPortal(dbus::Bus* bus,
