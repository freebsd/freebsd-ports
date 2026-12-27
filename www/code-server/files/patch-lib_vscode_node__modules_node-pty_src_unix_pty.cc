--- lib/vscode/node_modules/node-pty/src/unix/pty.cc.orig
+++ lib/vscode/node_modules/node-pty/src/unix/pty.cc
@@ -112,7 +112,7 @@
   int exit_code = 0, signal_code = 0;
 };
 
-#if defined(__linux__)
+#if defined(__linux__) || defined(__FreeBSD__)
 
 struct linux_dirent64 {
   uint64_t d_ino;
@@ -145,6 +145,7 @@
   }
   #endif
 
+#if defined(__linux__)
   int dir = open("/proc/self/fd", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
   if (dir != -1) {
     alignas(linux_dirent64) char buf[4096];
@@ -162,6 +163,7 @@
     if (n == 0)
       return;
   }
+#endif
 
   int fd;
   // Set the CLOEXEC flag on all open descriptors. Unconditionally try the first
