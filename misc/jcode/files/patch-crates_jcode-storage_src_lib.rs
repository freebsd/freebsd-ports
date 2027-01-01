--- crates/jcode-storage/src/lib.rs.orig	2026-12-31 00:00:00 UTC
+++ crates/jcode-storage/src/lib.rs	2027-01-01 16:00:00 UTC
@@ -157,7 +157,17 @@
     let _ = std::fs::create_dir_all(path);
     #[cfg(unix)]
     {
+        use std::os::unix::fs::MetadataExt;
         let _ = jcode_core::fs::set_directory_permissions_owner_only(path);
+        if !std::fs::symlink_metadata(path)
+            .is_ok_and(|meta| meta.is_dir() && meta.uid() == jcode_sys::geteuid())
+        {
+            eprintln!(
+                "jcode: {} is not a directory owned by the current user",
+                path.display()
+            );
+            std::process::exit(1);
+        }
     }
 }
 
