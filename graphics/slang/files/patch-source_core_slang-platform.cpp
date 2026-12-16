--- source/core/slang-platform.cpp.orig	2026-10-27 22:29:09 UTC
+++ source/core/slang-platform.cpp
@@ -24,6 +24,13 @@
 #include <unistd.h>
 #endif
 
+#if defined(__FreeBSD__)
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#include <dlfcn.h>
+#include <limits.h>
+#endif
+
 namespace Slang
 {
 // SharedLibrary
@@ -282,13 +289,22 @@ SLANG_COMPILE_TIME_ASSERT(E_OUTOFMEMORY == SLANG_E_OUT
 #else // _WIN32
 /* static */ SlangResult PlatformUtil::getInstancePath([[maybe_unused]] StringBuilder& out)
 {
-#if defined(__linux__) || defined(__CYGWIN__)
+#if defined(__linux__) || defined(__CYGWIN__) || defined(__FreeBSD)
+#if defined(__FreeBSD__)
     char path[PATH_MAX];
+    int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};
+    size_t len = PATH_MAX;
+
+    if (sysctl(mib, 4, path, &len, nullptr, 0) != 0)
+        return SLANG_FAIL;
+#else
+    char path[PATH_MAX];
     ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
     if (len == -1)
     {
         return SLANG_FAIL;
     }
+#endif
 
     path[len] = '\0';
     String pathString(path);
