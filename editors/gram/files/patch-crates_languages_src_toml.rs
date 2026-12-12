-- Use Linux binary release names for the Tombi/Taplo LSPs on FreeBSD.
-- upstreamed: https://github.com/zed-industries/zed/pull/68160

--- crates/languages/src/toml.rs.orig	2026-12-01 21:44:36 UTC
+++ crates/languages/src/toml.rs
@@ -25,6 +25,12 @@ impl TombiLspAdapter {
     const OS_NAME: &str = "unknown-linux-musl";
 }
 
+#[cfg(target_os = "freebsd")]
+impl TombiLspAdapter {
+    const GITHUB_ASSET_KIND: AssetKind = AssetKind::TarGz;
+    const OS_NAME: &str = "unknown-linux-musl";
+}
+
 #[cfg(target_os = "windows")]
 impl TombiLspAdapter {
     const GITHUB_ASSET_KIND: AssetKind = AssetKind::Zip;
@@ -179,6 +185,11 @@ impl TaploLspAdapter {
 }
 
 #[cfg(target_os = "linux")]
+impl TaploLspAdapter {
+    const OS_NAME: &str = "linux";
+}
+
+#[cfg(target_os = "freebsd")]
 impl TaploLspAdapter {
     const OS_NAME: &str = "linux";
 }
