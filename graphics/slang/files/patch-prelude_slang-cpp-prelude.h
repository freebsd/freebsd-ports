--- prelude/slang-cpp-prelude.h.orig	2026-10-27 21:45:18 UTC
+++ prelude/slang-cpp-prelude.h
@@ -142,7 +142,7 @@ Operating system defines, see http://sourceforge.net/p
 #define SLANG_WIN32 1
 #elif defined(__ANDROID__)
 #define SLANG_ANDROID 1
-#elif defined(__linux__) || defined(__CYGWIN__) /* note: __ANDROID__ implies __linux__ */
+#elif defined(__linux__) || defined(__CYGWIN__) || defined(__FreeBSD__) /* note: __ANDROID__ implies __linux__ */
 #define SLANG_LINUX 1
 #elif defined(__APPLE__) && !defined(SLANG_LLVM)
 #include "TargetConditionals.h"
