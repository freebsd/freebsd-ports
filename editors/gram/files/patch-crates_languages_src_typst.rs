-- Use Linux binary release names for the Typst/Tinymist LSP on FreeBSD.
-- upstreamed: https://github.com/zed-industries/zed/pull/68160

--- crates/languages/src/typst.rs.orig	2026-12-11 18:15:52 UTC
+++ crates/languages/src/typst.rs
@@ -28,6 +28,12 @@ impl TypstLspAdapter {
     const OS_NAME: &str = "unknown-linux-musl";
 }
 
+#[cfg(target_os = "freebsd")]
+impl TypstLspAdapter {
+    const GITHUB_ASSET_KIND: AssetKind = AssetKind::TarGz;
+    const OS_NAME: &str = "unknown-linux-musl";
+}
+
 #[cfg(target_os = "windows")]
 impl TypstLspAdapter {
     const GITHUB_ASSET_KIND: AssetKind = AssetKind::Zip;
