--- remoting/host/host_main.cc.orig	2026-12-02 00:03:02 UTC
+++ remoting/host/host_main.cc
@@ -43,8 +43,10 @@
 #include <signal.h>
 #endif  // BUILDFLAG(IS_POSIX)
 
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #if BUILDFLAG(IS_LINUX)
 #include <sys/prctl.h>
+#endif
 #include <unistd.h>
 
 #include "base/files/file_util.h"
@@ -88,13 +90,13 @@ int UrlForwarderConfiguratorMain();
 int RdpDesktopSessionMain();
 int UrlForwarderConfiguratorMain();
 #endif  // BUILDFLAG(IS_WIN)
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 int XSessionChooserMain();
 #endif  // BUILDFLAG(IS_LINUX)
 
 namespace {
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 // Creates `dir`, replacing any non-directory at that path, and sets its mode
 // to `mode`, deleting `dir` if that fails. Only does this in the daemon
 // process, which is always run as root, so a new `dir` is owned by root.
@@ -225,7 +227,7 @@ MainRoutineFn SelectMainRoutine(const std::string& pro
   } else if (process_type == kProcessTypeUrlForwarderConfigurator) {
     main_routine = &UrlForwarderConfiguratorMain;
 #endif  // BUILDFLAG(IS_WIN)
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   } else if (process_type == kProcessTypeXSessionChooser) {
     main_routine = &XSessionChooserMain;
 #endif  // BUILDFLAG(IS_LINUX)
@@ -362,7 +364,7 @@ int HostMain(int argc, char** argv) {
   }
 #endif  // !BUILDFLAG(IS_CHROMEOS)
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // Allow other users to list and read files and directories, but not write to
   // it.
   EnsureRootOwnedDirectory(GetVarLibDir(), 0755);
@@ -377,7 +379,7 @@ int HostMain(int argc, char** argv) {
   // Note that we enable crash reporting only if the user has opted in to having
   // the crash reports uploaded.
   if (IsUsageStatsAllowed()) {
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
     if (command_line->HasSwitch(kCrashpadHandlerSocketFd)) {
       std::string fd_str =
           command_line->GetSwitchValueASCII(kCrashpadHandlerSocketFd);
