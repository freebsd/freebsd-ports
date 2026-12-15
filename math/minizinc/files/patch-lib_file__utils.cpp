-- override lib path with FREEBSD_MZN_STDLIB_DIR

--- lib/file_utils.cpp.orig	2026-12-14 23:56:01 UTC
+++ lib/file_utils.cpp
@@ -368,6 +368,9 @@ std::string share_directory() {
   if (FileUtils::file_exists(static_stdlib_dir + "/std/stdlib.mzn")) {
     return static_stdlib_dir;
   }
+#if defined(__FreeBSD__)
+    return FREEBSD_MZN_STDLIB_DIR;
+#endif
   auto mypath = to_path(FileUtils::progpath());
   if (mypath.empty()) {
     return "";
