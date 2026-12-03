--- source/system/shared_memory.cpp.orig	2026-02-27 14:10:30 UTC
+++ source/system/shared_memory.cpp
@@ -16,6 +16,7 @@
 
 #if defined(unix) || defined(__unix) || defined(__unix__) || defined(__APPLE__)
 #include <sys/mman.h>
+#include <sys/stat.h>
 #include <fcntl.h>
 #include <unistd.h>
 #elif defined(_WIN32) || defined(_WIN64)
