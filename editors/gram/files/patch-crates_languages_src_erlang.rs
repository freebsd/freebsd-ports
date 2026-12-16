-- Use Linux binary release names for the Erlang LP language server on FreeBSD.
-- upstreamed: https://github.com/zed-industries/zed/pull/68160

--- crates/languages/src/erlang.rs.orig	2026-12-01 21:44:36 UTC
+++ crates/languages/src/erlang.rs
@@ -90,6 +90,12 @@ impl ElpAdapter {
     const OS_TARGET: &str = "unknown-linux-gnu";
 }
 
+#[cfg(target_os = "freebsd")]
+impl ElpAdapter {
+    const OS_NAME: &str = "linux";
+    const OS_TARGET: &str = "unknown-linux-gnu";
+}
+
 impl ElpAdapter {
     const SERVER_NAME: LanguageServerName = LanguageServerName::new_static("elp");
     #[cfg(not(target_os = "windows"))]
