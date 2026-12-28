--- mullvad-problem-report/src/lib.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-problem-report/src/lib.rs
@@ -96,7 +96,7 @@ pub enum LogError {
     #[error("Error reading the contents of log file: {path}")]
     ReadLogError { path: String },
 
-    #[cfg(any(target_os = "linux", target_os = "macos"))]
+    #[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
     #[error("No home directory for current user")]
     NoHomeDir,
 
