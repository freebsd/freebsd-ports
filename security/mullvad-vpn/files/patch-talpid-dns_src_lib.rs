--- talpid-dns/src/lib.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-dns/src/lib.rs
@@ -9,6 +9,10 @@ mod imp;
 #[path = "macos.rs"]
 mod imp;
 
+#[cfg(target_os = "freebsd")]
+#[path = "freebsd.rs"]
+mod imp;
+
 #[cfg(target_os = "linux")]
 #[path = "linux/mod.rs"]
 mod imp;
