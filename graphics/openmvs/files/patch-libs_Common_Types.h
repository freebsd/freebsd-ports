--- libs/Common/Types.h.orig	2026-01-01 00:00:00 UTC
+++ libs/Common/Types.h
@@ -146,6 +146,8 @@
 #define __BYTE_ORDER __LITTLE_ENDIAN
 #elif defined(__APPLE__)
 #include <machine/endian.h>
+#elif defined(__FreeBSD__)
+#include <sys/endian.h>
 #elif defined(__GNUC__)
 #include <endian.h>
 #endif
@@ -194,6 +196,9 @@
 # elif defined(__APPLE__)
 #  include <pthread.h>
 inline pid_t GetCurrentThreadId() { uint64_t tid64; pthread_threadid_np(NULL, &tid64); return (pid_t)tid64; }
+# elif defined(__FreeBSD__)
+#  include <pthread.h>
+inline pid_t GetCurrentThreadId() { uint64_t tid64 = (uint64_t)pthread_self(); return (pid_t)tid64; }
 #  define __THREAD__ ((unsigned)GetCurrentThreadId())
 # else
 #  include <sys/syscall.h>
