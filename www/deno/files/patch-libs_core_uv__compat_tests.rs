--- libs/core/uv_compat/tests.rs	2026-12-09 12:26:58 UTC
+++ libs/core/uv_compat/tests.rs
@@ -2009,6 +2009,10 @@ unsafe fn set_errno(val: i32) {
   unsafe {
     *libc::__error() = val;
   }
+  #[cfg(target_os = "freebsd")]
+  unsafe {
+    *libc::__error() = val;
+  }
   #[cfg(target_os = "linux")]
   unsafe {
     *libc::__errno_location() = val;
