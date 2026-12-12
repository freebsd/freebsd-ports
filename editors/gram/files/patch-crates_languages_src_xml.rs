-- Use Linux binary release names for the XML LSP on FreeBSD.
-- upstreamed: https://github.com/zed-industries/zed/pull/68160

--- crates/languages/src/xml.rs.orig	2026-12-01 21:44:36 UTC
+++ crates/languages/src/xml.rs
@@ -22,6 +22,11 @@ impl XmlLspAdapter {
     const OS_NAME: &str = "linux";
 }
 
+#[cfg(target_os = "freebsd")]
+impl XmlLspAdapter {
+    const OS_NAME: &str = "linux";
+}
+
 #[cfg(target_os = "windows")]
 impl XmlLspAdapter {
     const OS_NAME: &str = "windows32";
