--- crates/jcode-harness-api/src/sockets.rs.orig	2026-12-31 00:00:00 UTC
+++ crates/jcode-harness-api/src/sockets.rs	2027-01-01 16:00:00 UTC
@@ -77,7 +77,22 @@
     if let Ok(custom) = jcode_env::var("JCODE_SOCKET") {
         return PathBuf::from(custom);
     }
-    runtime_dir().join("jcode.sock")
+    daemon_runtime_dir().join("jcode.sock")
+}
+
+#[cfg(unix)]
+fn daemon_runtime_dir() -> PathBuf {
+    let dir = runtime_dir();
+    if dir == fallback_runtime_dir() {
+        std::env::temp_dir().join(format!("jcode-{}", jcode_sys::geteuid()))
+    } else {
+        dir
+    }
+}
+
+#[cfg(not(unix))]
+fn daemon_runtime_dir() -> PathBuf {
+    runtime_dir()
 }
 
 #[cfg(test)]
