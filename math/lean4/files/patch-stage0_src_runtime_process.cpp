--- stage0/src/runtime/process.cpp.orig	2026-12-14 17:50:07 UTC
+++ stage0/src/runtime/process.cpp
@@ -20,6 +20,10 @@ Author: Jared Roesch
 #include <sys/syscall.h>
 #endif
 
+#ifdef __FreeBSD__
+#include <pthread_np.h>
+#endif
+
 #include "runtime/object.h"
 #include "runtime/io.h"
 #include "runtime/sstream.h"
@@ -84,6 +88,8 @@ extern "C" LEAN_EXPORT uint64_t lean_io_get_tid() {
     lean_always_assert(pthread_threadid_np(NULL, &tid) == 0);
 #elif defined(LEAN_EMSCRIPTEN)
     tid = 0;
+#elif defined(__FreeBSD__)
+    tid = (pid_t)pthread_getthreadid_np();
 #else
     // since Linux 2.4.11, our glibc 2.27 requires at least 3.2
     // glibc 2.30 would provide a wrapper
