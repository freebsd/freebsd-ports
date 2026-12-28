--- talpid-platform-metadata/src/lib.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-platform-metadata/src/lib.rs
@@ -7,6 +7,10 @@ mod imp;
 #[path = "macos.rs"]
 mod imp;
 
+#[cfg(target_os = "freebsd")]
+#[path = "freebsd.rs"]
+mod imp;
+
 #[cfg(windows)]
 #[path = "windows.rs"]
 mod imp;
