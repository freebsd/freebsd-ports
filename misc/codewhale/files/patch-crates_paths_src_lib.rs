--- crates/paths/src/lib.rs.orig	2026-12-30 00:00:00 UTC
+++ crates/paths/src/lib.rs	2027-01-01 12:00:00 UTC
@@ -229,7 +229,7 @@
     }
     #[cfg(not(windows))]
     {
-        Some(PathBuf::from("/etc/codewhale"))
+        Some(PathBuf::from("%%PREFIX%%/etc/codewhale"))
     }
 }
 
