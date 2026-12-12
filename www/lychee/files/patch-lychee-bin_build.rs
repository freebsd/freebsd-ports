--- lychee-bin/build.rs.orig	2026-12-12 13:20:13 UTC
+++ lychee-bin/build.rs
@@ -12,11 +12,5 @@ fn git_date() -> String {
 
 /// Get the commit date of HEAD with git
 fn git_date() -> String {
-    let output = Command::new("git")
-        .current_dir(env!("CARGO_MANIFEST_DIR"))
-        .args(["show", "--no-patch", "--format=%cs", "HEAD"])
-        .output()
-        .expect("Error while trying to determine latest commit date");
-
-    String::from_utf8(output.stdout).expect("Unable to read stdout to string")
+    "%%LYCHEE_GIT_DATE%%".to_string()
 }
