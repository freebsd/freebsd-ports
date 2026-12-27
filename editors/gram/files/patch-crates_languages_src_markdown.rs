-- Use Linux binary release names for the Zk LSP on FreeBSD.
-- upstreamed: https://github.com/zed-industries/zed/pull/68160

--- crates/languages/src/markdown.rs.orig	2026-12-11 18:15:48 UTC
+++ crates/languages/src/markdown.rs
@@ -24,6 +24,12 @@ impl ZkLspAdapter {
     const OS_NAME: &str = "linux";
 }
 
+#[cfg(target_os = "freebsd")]
+impl ZkLspAdapter {
+    const GITHUB_ASSET_KIND: AssetKind = AssetKind::TarGz;
+    const OS_NAME: &str = "linux";
+}
+
 #[cfg(target_os = "windows")]
 impl ZkLspAdapter {
     const GITHUB_ASSET_KIND: AssetKind = AssetKind::TarGz;
