--- ../boring-signal-v5.4.0/boring-sys/build/main.rs.orig	2024-04-27 16:40:34 UTC
+++ ../boring-signal-v5.4.0/boring-sys/build/main.rs
@@ -487,9 +487,9 @@ fn ensure_patches_applied(config: &Config) -> io::Resu
     lock_file.lock()?;
 
     // NOTE: init git in the copied files, so we can apply patches
-    if !has_git {
-        run_command(git_command().arg("init").current_dir(src_path))?;
-    }
+//    if !has_git {
+//        run_command(git_command().arg("init").current_dir(src_path))?;
+//    }
 
     if config.features.allow_crl_extensions_bad_version {
         println!(
@@ -539,12 +539,17 @@ fn apply_patch(config: &Config, patch_name: &str) -> i
         args.push("-p2");
     }
 
-    run_command(
-        git_command()
-            .args(&args)
-            .arg(cmd_path)
-            .current_dir(src_path),
-    )?;
+//    run_command(
+//        git_command()
+//            .args(&args)
+//            .arg(cmd_path)
+//            .current_dir(src_path),
+//    )?;
+
+    Command::new("patch")
+        .args(["-p 1"])
+        .arg(cmd_path)
+        .current_dir(src_path);
 
     Ok(())
 }
