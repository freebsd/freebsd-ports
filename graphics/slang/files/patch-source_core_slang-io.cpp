--- source/core/slang-io.cpp.orig	2026-10-27 21:46:26 UTC
+++ source/core/slang-io.cpp
@@ -22,7 +22,7 @@
 // clang-format on
 #endif
 
-#if defined(__linux__) || defined(__CYGWIN__) || SLANG_APPLE_FAMILY || SLANG_WASM
+#if defined(__linux__) || defined(__CYGWIN__) || defined(__FreeBSD__) || SLANG_APPLE_FAMILY || SLANG_WASM
 #include <fcntl.h>
 #include <unistd.h>
 // For Path::find
@@ -42,6 +42,13 @@
 #include <stdio.h>
 #include <stdlib.h>
 
+#if defined(__FreeBSD__)
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#include <dlfcn.h>
+#include <limits.h>
+#endif
+
 namespace Slang
 {
 
@@ -1011,7 +1018,18 @@ static SlangResult _calcExectuablePath(char* outPath, 
     return SLANG_E_BUFFER_TOO_SMALL;
 #elif SLANG_LINUX_FAMILY
 
-#if defined(__linux__) || defined(__CYGWIN__)
+#if defined (__FreeBSD__)
+
+    int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};
+    size_t len = bufferSize;
+
+    if (len < PATH_MAX)
+        return SLANG_E_BUFFER_TOO_SMALL;
+    if (sysctl(mib, 4, outPath, &len, nullptr, 0) == 0)
+        return SLANG_OK;
+    return SLANG_FAIL;
+
+#elif defined(__linux__) || defined(__CYGWIN__)
     // https://linux.die.net/man/2/readlink
     // Mark last byte with 0, so can check overrun
     ssize_t resSize = ::readlink("/proc/self/exe", outPath, bufferSize);
