--- talpid-core/src/offline/mod.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-core/src/offline/mod.rs
@@ -10,6 +10,10 @@ mod imp;
 #[path = "macos.rs"]
 mod imp;
 
+#[cfg(target_os = "freebsd")]
+#[path = "freebsd.rs"]
+mod imp;
+
 #[cfg(target_os = "windows")]
 #[path = "windows.rs"]
 mod imp;
