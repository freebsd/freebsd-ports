--- stage0/src/runtime/io.cpp.orig	2026-12-14 17:50:07 UTC
+++ stage0/src/runtime/io.cpp
@@ -60,10 +60,12 @@ Authors: Leonardo de Moura, Sebastian Ullrich
 
 #ifndef LEAN_WINDOWS
 #ifndef __APPLE__
+#if defined(__linux__)
 #include <sys/syscall.h>
 #include <linux/fs.h> // RENAME_NOREPLACE
 #endif
 #endif
+#endif
 
 namespace lean {
 
@@ -1285,9 +1287,13 @@ extern "C" LEAN_EXPORT obj_res lean_io_rename_if_new(b
 #else
 #if defined(__APPLE__)
     bool ok = renameatx_np(AT_FDCWD, from_str, AT_FDCWD, to_str, RENAME_EXCL) == 0;
-#else
+#elif defined(__linux__)
     // glibc 2.26 does not yet have `renameat2` (2.28+)
     bool ok = syscall(SYS_renameat2, AT_FDCWD, from_str, AT_FDCWD, to_str, RENAME_NOREPLACE) == 0;
+#elif defined(__FreeBSD__)
+    bool ok = renameat2(AT_FDCWD, from_str, AT_FDCWD, to_str, AT_RENAME_NOREPLACE) == 0;
+#else
+#   error "Unknown system"
 #endif
     if (!ok) {
         std::ostringstream s;
@@ -1478,7 +1484,14 @@ extern "C" LEAN_EXPORT obj_res lean_io_app_path() {
     // Linux version
     char dest[PATH_MAX];
     memset(dest, 0, PATH_MAX);
+#if defined(__linux__)
     if (readlink("/proc/self/exe", dest, PATH_MAX - 1) == -1) {
+#elif defined(__FreeBSD__)
+    if (readlink("/proc/curproc/file", dest, PATH_MAX - 1) == -1) {
+#else
+    if (0) {
+#   error "Unknown platform"
+#endif
         return io_result_mk_error("failed to locate application");
     } else {
         return io_result_mk_ok(mk_string(dest));
