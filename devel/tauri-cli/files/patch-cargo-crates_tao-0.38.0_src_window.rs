--- cargo-crates/tao-0.38.0/src/window.rs.orig	2026-12-06 20:19:04 UTC
+++ cargo-crates/tao-0.38.0/src/window.rs
@@ -1234,7 +1234,7 @@ impl Window {
   ///
   /// - **iOS / Android / Windows:** Unsupported.
   pub fn set_visible_on_all_workspaces(&self, #[allow(unused)] visible: bool) {
-    #[cfg(any(target_os = "macos", target_os = "linux"))]
+    #[cfg(any(target_os = "macos", target_os = "linux", target_os = "freebsd"))]
     self.window.set_visible_on_all_workspaces(visible)
   }
 
