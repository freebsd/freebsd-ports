--- cli/tools/bench/mitata.rs	2026-12-10 23:44:26 UTC
+++ cli/tools/bench/mitata.rs
@@ -96,6 +96,12 @@ pub mod cpu {
     return linux();
     #[cfg(target_os = "macos")]
     return macos();
+    #[cfg(any(
+      target_os = "freebsd",
+      target_os = "netbsd",
+      target_os = "openbsd"
+    ))]
+    return bsd();
     #[cfg(target_os = "windows")]
     return windows();
 
@@ -103,6 +109,18 @@ pub mod cpu {
     {
       "unknown".to_string()
     }
+  }
+
+  pub fn bsd() -> String {
+    std::process::Command::new("sysctl")
+      .arg("-n")
+      .arg("hw.model")
+      .output()
+      .ok()
+      .and_then(|output| String::from_utf8(output.stdout).ok())
+      .map(|model| model.trim().to_string())
+      .filter(|model| !model.is_empty())
+      .unwrap_or_else(|| "unknown".to_string())
   }
 
   pub fn macos() -> String {
