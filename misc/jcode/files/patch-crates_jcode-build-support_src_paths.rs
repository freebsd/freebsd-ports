--- crates/jcode-build-support/src/paths.rs.orig	2026-12-31 00:00:00 UTC
+++ crates/jcode-build-support/src/paths.rs	2027-01-01 16:00:00 UTC
@@ -452,6 +452,12 @@
 /// - Then stable channel path
 /// - Finally currently running executable
 pub fn client_update_candidate(is_selfdev_session: bool) -> Option<(PathBuf, &'static str)> {
+    if !is_selfdev_session
+        && let Some(installed) = existing_binary(Ok(PathBuf::from("%%PREFIX%%/bin/jcode")), "current")
+    {
+        return Some(installed);
+    }
+
     if let Some(current) = existing_binary(current_binary_path(), "current") {
         return Some(current);
     }
@@ -486,6 +492,12 @@
 /// shared-server channel (or stable as fallback), so local dirty self-dev builds
 /// stop taking out every client by accident.
 pub fn shared_server_update_candidate(is_selfdev_session: bool) -> Option<(PathBuf, &'static str)> {
+    if !is_selfdev_session
+        && let Some(installed) = existing_binary(Ok(PathBuf::from("%%PREFIX%%/bin/jcode")), "current")
+    {
+        return Some(installed);
+    }
+
     let shared_server = existing_binary(shared_server_binary_path(), "shared-server");
     if is_selfdev_session {
         if let Some(shared_server) = shared_server {
