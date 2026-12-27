--- src/GlobalHotkeys/GlobalHotkeysLinux.cpp.orig	2026-12-11 11:14:15 UTC
+++ src/GlobalHotkeys/GlobalHotkeysLinux.cpp
@@ -149,7 +149,8 @@ namespace gsr {
             }
             return false;
         } else if(pid == 0) { /* child */
-            prctl(PR_SET_PDEATHSIG, SIGTERM);
+            int pdeathsig = SIGTERM;
+            procctl(P_PID, getpid(), PROC_PDEATHSIG_CTL, &pdeathsig);
             dup2(read_pipes[PIPE_WRITE], STDOUT_FILENO);
             for(int i = 0; i < 2; ++i) {
                 close(read_pipes[i]);
