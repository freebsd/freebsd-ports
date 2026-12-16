--- source/core/slang-stream.cpp.orig	2026-10-28 00:54:23 UTC
+++ source/core/slang-stream.cpp
@@ -8,6 +8,16 @@
 #include <stdio.h>
 #include <thread>
 
+#if defined(__FreeBSD__)
+#define fpos64_t  fpos_t
+#define fgetpos64 fgetpos
+#define fsetpos64 fsetpos
+#define fseeko64  fseeko
+#define ftello64  ftello
+#define fopen64   fopen
+#define off64_t   off_t
+#endif
+
 namespace Slang
 {
 
