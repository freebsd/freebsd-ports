--- ../boring-signal-v5.3.0/boring-sys/build/main.rs.orig	2026-11-29 14:12:55.759873000 +0100
+++ ../boring-signal-v5.3.0/boring-sys/build/main.rs	2026-11-29 14:13:23.724071000 +0100
@@ -486,11 +486,6 @@
 
     lock_file.lock()?;
 
-    // NOTE: init git in the copied files, so we can apply patches
-    if !has_git {
-        run_command(Command::new("git").arg("init").current_dir(src_path))?;
-    }
-
     if config.features.allow_crl_extensions_bad_version {
         println!(
             "cargo:warning=applying the patch for disabling CRL version \
@@ -532,7 +527,7 @@
     #[cfg(windows)]
     let cmd_path = config.manifest_dir.join("patches").join(patch_name);
 
-    let mut args = vec!["apply", "-v", "--whitespace=fix"];
+    let mut args = vec!["-p1"];
 
     // non-bazel versions of BoringSSL have no src/ dir
     if config.is_bazel {
@@ -540,7 +535,7 @@
     }
 
     run_command(
-        Command::new("git")
+        Command::new("patch")
             .args(&args)
             .arg(cmd_path)
             .current_dir(src_path),
