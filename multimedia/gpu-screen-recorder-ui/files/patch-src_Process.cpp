--- src/Process.cpp.orig	2026-12-11 11:14:15 UTC
+++ src/Process.cpp
@@ -98,7 +98,8 @@ namespace gsr {
     }
 
     [[noreturn]] static void exec_child_program(const char **args) {
-        prctl(PR_SET_PDEATHSIG, SIGTERM);
+        int pdeathsig = SIGTERM;
+        procctl(P_PID, getpid(), PROC_PDEATHSIG_CTL, &pdeathsig);
         execvp(args[0], (char* const*)args);
         perror(args[0]);
         _exit(127);
