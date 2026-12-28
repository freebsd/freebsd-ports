--- mullvad-paths/src/resources.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-paths/src/resources.rs
@@ -7,6 +7,12 @@ pub fn get_resource_dir() -> PathBuf {
     }
 }
 
+#[cfg(target_os = "freebsd")]
+pub fn get_default_resource_dir() -> PathBuf {
+    PathBuf::from("%%PREFIX%%/share").join(crate::PRODUCT_NAME)
+}
+
+#[cfg(not(target_os = "freebsd"))]
 pub fn get_default_resource_dir() -> PathBuf {
     match env::current_exe() {
         Ok(mut path) => {
