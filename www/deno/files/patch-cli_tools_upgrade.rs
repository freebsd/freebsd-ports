--- cli/tools/upgrade.rs	2026-12-09 12:26:58 UTC
+++ cli/tools/upgrade.rs
@@ -2129,6 +2129,7 @@ mod test {
 
   use super::*;
 
+  #[cfg(any(target_os = "linux", target_os = "macos", target_os = "windows"))]
   #[test]
   fn test_get_pr_artifact_name() {
     let name = get_pr_artifact_name().unwrap();
@@ -2155,6 +2156,7 @@ mod test {
     );
   }
 
+  #[cfg(any(target_os = "linux", target_os = "macos", target_os = "windows"))]
   #[test]
   fn test_get_pr_debug_artifact_name() {
     let release_name = get_pr_artifact_name().unwrap();
