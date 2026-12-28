--- talpid-core/src/lib.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-core/src/lib.rs
@@ -10,6 +10,7 @@ mod offline;
 mod offline;
 
 /// Split tunneling
+#[cfg(not(target_os = "freebsd"))]
 pub mod split_tunnel;
 
 /// Helper function to preserve previous log files.
