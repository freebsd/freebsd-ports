--- vita3k/io/src/io.cpp.orig	2026-12-10 02:12:22 UTC
+++ vita3k/io/src/io.cpp
@@ -54,7 +54,7 @@
 #include <string_view>
 #include <vector>
 
-#if defined(__aarch64__) && defined(__APPLE__)
+#if defined(__aarch64__) && defined(__APPLE__) || defined(__FreeBSD__)
 #define stat64 stat
 #endif
 
