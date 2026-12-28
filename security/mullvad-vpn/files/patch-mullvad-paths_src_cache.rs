--- mullvad-paths/src/cache.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-paths/src/cache.rs
@@ -19,7 +19,7 @@ pub fn get_cache_dir() -> Result<PathBuf> {
     }
 }
 
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "freebsd"))]
 pub fn get_default_cache_dir() -> Result<PathBuf> {
     let dir = PathBuf::from("/var/cache").join(crate::PRODUCT_NAME);
     Ok(dir)
