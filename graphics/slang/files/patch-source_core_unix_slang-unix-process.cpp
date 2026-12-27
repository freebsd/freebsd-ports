--- source/core/unix/slang-unix-process.cpp.orig	2026-10-28 00:57:58 UTC
+++ source/core/unix/slang-unix-process.cpp
@@ -21,7 +21,11 @@
 #include <time.h>
 #include <unistd.h>
 
+#if defined(__FreeBSD__)
+extern char** environ __attribute__((weak));
+#else
 extern char** environ;
+#endif
 
 namespace Slang
 {
