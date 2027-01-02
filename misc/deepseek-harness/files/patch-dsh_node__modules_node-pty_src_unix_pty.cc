FreeBSD can close all inherited descriptors in the forkpty child directly.

--- dsh/node_modules/node-pty/src/unix/pty.cc.orig	1971-12-10 00:00:00 UTC
+++ dsh/node_modules/node-pty/src/unix/pty.cc
@@ -144,6 +144,11 @@ pty_close_inherited_fds() {
     if (SetCloseOnExec(fd) && fd > 15)
       break;
 }
+#elif defined(__FreeBSD__)
+static void
+pty_close_inherited_fds() {
+  closefrom(3);
+}
 #endif
 
 void SetupExitCallback(Napi::Env env, Napi::Function cb, pid_t pid) {
