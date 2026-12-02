--- vita3k/io/src/io.cpp.orig	2026-11-30 22:57:59 UTC
+++ vita3k/io/src/io.cpp
@@ -44,7 +44,7 @@
 #include <iterator>
 #include <string>
 
-#if defined(__aarch64__) && defined(__APPLE__)
+#if defined(__aarch64__) && defined(__APPLE__) || defined(__FreeBSD__)
 #define stat64 stat
 #endif
 
