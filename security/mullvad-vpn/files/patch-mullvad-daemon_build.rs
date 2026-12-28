--- mullvad-daemon/build.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-daemon/build.rs
@@ -47,6 +47,12 @@ fn commit_date() -> String {
 }
 
 fn commit_date() -> String {
+    // Allow building from a source archive.
+    println!("cargo::rerun-if-env-changed=MULLVAD_COMMIT_DATE");
+    if let Ok(date) = env::var("MULLVAD_COMMIT_DATE") {
+        return date;
+    }
+
     let output = Command::new("git")
         .args(["log", "-1", "--date=short", "--pretty=format:%cd"])
         .output()
@@ -62,6 +68,7 @@ enum Os {
     Windows,
     Macos,
     Linux,
+    Freebsd,
     Android,
 }
 
@@ -71,6 +78,7 @@ fn target_os() -> Os {
         "windows" => Os::Windows,
         "macos" => Os::Macos,
         "linux" => Os::Linux,
+        "freebsd" => Os::Freebsd,
         "android" => Os::Android,
         _ => panic!("Unsupported target os: {target_os}"),
     }
