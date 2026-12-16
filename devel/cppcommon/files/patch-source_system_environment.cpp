--- source/system/environment.cpp.orig	2026-02-27 14:10:30 UTC
+++ source/system/environment.cpp
@@ -21,7 +21,7 @@
 #include <locale>
 #include <sstream>
 
-#if defined(__APPLE__)
+#if defined(__APPLE__) || defined(__FreeBSD__)
 #include <sys/sysctl.h>
 extern char **environ;
 #elif defined(unix) || defined(__unix) || defined(__unix__)
@@ -50,7 +50,7 @@ bool Environment::Is64BitOS()
 
 bool Environment::Is64BitOS()
 {
-#if defined(__APPLE__)
+#if defined(__APPLE__) || defined(__FreeBSD__)
     return true;
 #elif defined(linux) || defined(__linux) || defined(__linux__)
     struct stat buffer;
@@ -119,7 +119,7 @@ std::string Environment::OSVersion()
 
 std::string Environment::OSVersion()
 {
-#if defined(__APPLE__)
+#if defined(__APPLE__) || defined(__FreeBSD__)
     char result[1024];
     size_t size = sizeof(result);
     if (sysctlbyname("kern.osrelease", result, &size, nullptr, 0) == 0)
