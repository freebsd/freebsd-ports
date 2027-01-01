--- crates/release/src/autoupdate.rs.orig	2026-12-30 00:00:00 UTC
+++ crates/release/src/autoupdate.rs	2027-01-01 12:00:00 UTC
@@ -92,10 +92,10 @@
     } else if cfg!(target_os = "macos") {
         vec![
             PathBuf::from("/Library/Application Support/Codewhale/policy.toml"),
-            PathBuf::from("/etc/codewhale/policy.toml"),
+            PathBuf::from("%%PREFIX%%/etc/codewhale/policy.toml"),
         ]
     } else {
-        vec![PathBuf::from("/etc/codewhale/policy.toml")]
+        vec![PathBuf::from("%%PREFIX%%/etc/codewhale/policy.toml")]
     }
 }
 
