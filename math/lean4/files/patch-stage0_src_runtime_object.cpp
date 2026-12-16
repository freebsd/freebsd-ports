-- fix breakage caused by strict matching of the throw() attribute in FreeBSD 16.0

--- stage0/src/runtime/object.cpp.orig	2026-12-14 17:50:07 UTC
+++ stage0/src/runtime/object.cpp
@@ -24,6 +24,8 @@ Author: Leonardo de Moura
 #include "runtime/io.h"
 #include "runtime/hash.h"
 
+#include <sys/param.h>
+
 #if defined(__GLIBC__) || defined(__APPLE__)
     #define LEAN_SUPPORTS_BACKTRACE 1
 #else
@@ -63,7 +65,11 @@ __attribute__((nothrow))
 // `__attribute__((nothrow))` to be present or `noexcept`.
 __attribute__((nothrow))
 #endif
+#if !defined(__FreeBSD__) || __FreeBSD_version < 1500000
 __attribute__((weak)) void free_sized(void *ptr, size_t) {
+#else
+__attribute__((weak)) void free_sized(void *ptr, size_t) throw() {
+#endif
     free(ptr);
 }
 #endif
