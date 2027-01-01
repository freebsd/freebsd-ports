--- crates/jcode-app-core/src/server/util.rs.orig	2026-12-31 00:00:00 UTC
+++ crates/jcode-app-core/src/server/util.rs	2027-01-01 16:00:00 UTC
@@ -119,7 +119,7 @@
 fn newest_reload_candidate(is_selfdev_session: bool) -> Option<(PathBuf, &'static str)> {
     let ordered = [
         server_update_candidate(is_selfdev_session),
-        server_update_candidate(!is_selfdev_session),
+        server_update_candidate(false),
     ];
     let with_mtimes = ordered.into_iter().flatten().map(|candidate| {
         // Compare payloads, not release wrapper scripts (whose mtimes carry no
