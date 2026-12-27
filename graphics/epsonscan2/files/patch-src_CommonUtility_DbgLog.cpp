--- src/CommonUtility/DbgLog.cpp.orig	2026-11-13 08:55:15 UTC
+++ src/CommonUtility/DbgLog.cpp
@@ -24,6 +24,9 @@
 #endif
 
 #include <sys/syscall.h>
+#if __FreeBSD__
+#include <pthread_np.h>
+#endif
 #include <sys/time.h>
 #include <boost/range/iterator_range.hpp>
 //#include <boost/regex.hpp>
@@ -87,6 +90,8 @@ GetCurrentThreadId(void)
 {
 #if TARGET_OS_IPHONE
     return (DWORD)pthread_mach_thread_np(pthread_self());
+#elif __FreeBSD__
+    return pthread_getthreadid_np();
 #else
 	return syscall(SYS_gettid);
 #endif
