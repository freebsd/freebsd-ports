--- include/slang.h.orig	2026-10-17 00:53:54 UTC
+++ include/slang.h
@@ -98,7 +98,7 @@ Most applications should not need to touch this sectio
         #define SLANG_WIN32 1
     #elif defined(__ANDROID__)
         #define SLANG_ANDROID 1
-    #elif defined(__linux__) || defined(__CYGWIN__) /* note: __ANDROID__ implies __linux__ */
+    #elif defined(__linux__) || defined(__CYGWIN__) || defined(__FreeBSD__)/* note: __ANDROID__ implies __linux__ */
         #define SLANG_LINUX 1
     #elif defined(__APPLE__)
         #include "TargetConditionals.h"
@@ -549,7 +549,7 @@ SLANG_COMPILE_TIME_ASSERT((SLANG_PTR_IS_64 ? 8 : 4) ==
 
 // Backtrace
 #if SLANG_LINUX_FAMILY
-    #include <features.h> // for __GLIBC__ define, if using GNU libc
+    // #include <features.h> // for __GLIBC__ define, if using GNU libc
     #if defined(__GLIBC__) || (__ANDROID_API__ >= 33)
         #define SLANG_HAS_BACKTRACE 1
     #else
