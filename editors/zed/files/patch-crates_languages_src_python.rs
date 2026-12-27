--- crates/languages/src/python.rs.orig	2026-12-16 15:10:32 UTC
+++ crates/languages/src/python.rs
@@ -2756,6 +2756,12 @@ impl PyreflyLspAdapter {
     const ARCH_SERVER_NAME: &str = "linux";
 }
 
+#[cfg(target_os = "freebsd")]
+impl PyreflyLspAdapter {
+    const GITHUB_ASSET_KIND: AssetKind = AssetKind::TarGz;
+    const ARCH_SERVER_NAME: &str = "freebsd";
+}
+
 #[cfg(target_os = "windows")]
 impl PyreflyLspAdapter {
     const GITHUB_ASSET_KIND: AssetKind = AssetKind::Zip;
