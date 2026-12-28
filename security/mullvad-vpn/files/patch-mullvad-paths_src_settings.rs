--- mullvad-paths/src/settings.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-paths/src/settings.rs
@@ -26,6 +26,11 @@ pub fn get_default_settings_dir() -> Result<PathBuf> {
 
 #[cfg(unix)]
 pub fn get_default_settings_dir() -> Result<PathBuf> {
-    let dir = PathBuf::from("/etc").join(crate::PRODUCT_NAME);
+    let dir = PathBuf::from(if cfg!(target_os = "freebsd") {
+        "%%PREFIX%%/etc"
+    } else {
+        "/etc"
+    })
+    .join(crate::PRODUCT_NAME);
     Ok(dir)
 }
