--- talpid-platform-metadata/src/freebsd.rs.orig	2026-12-27 00:00:00 UTC
+++ talpid-platform-metadata/src/freebsd.rs
@@ -0,0 +1,22 @@
+use crate::command::command_stdout_lossy;
+
+pub fn version() -> String {
+    format!("FreeBSD {}", release(&["-u"]))
+}
+
+pub fn short_version() -> String {
+    let release = release(&["-u"]);
+    // Only include the version, for example "15.1"
+    format!("FreeBSD {}", release.split('-').next().unwrap_or(&release))
+}
+
+pub fn extra_metadata() -> impl Iterator<Item = (String, String)> {
+    [("kernel".to_owned(), release(&["-k"]))].into_iter()
+}
+
+fn release(args: &[&str]) -> String {
+    command_stdout_lossy("/bin/freebsd-version", args)
+        .ok()
+        .filter(|version| !version.is_empty())
+        .unwrap_or_else(|| "[Failed to detect version]".to_owned())
+}
