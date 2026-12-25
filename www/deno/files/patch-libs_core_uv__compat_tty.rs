--- libs/core/uv_compat/tty.rs	2026-12-07 00:00:00 UTC
+++ libs/core/uv_compat/tty.rs
@@ -381,7 +381,7 @@
   }
 
   /// Get a pointer to the thread-local errno value.
-  #[cfg(target_os = "macos")]
+  #[cfg(any(target_os = "macos", target_os = "freebsd"))]
   fn errno_location() -> *mut c_int {
     unsafe extern "C" {
       fn __error() -> *mut c_int;
@@ -408,6 +408,7 @@
   #[cfg(not(any(
     target_os = "macos",
     target_os = "linux",
+    target_os = "freebsd",
     target_os = "android"
   )))]
   fn errno_location() -> *mut c_int {
