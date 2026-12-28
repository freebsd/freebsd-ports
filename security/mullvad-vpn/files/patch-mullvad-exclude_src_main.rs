--- mullvad-exclude/src/main.rs.orig	2026-12-27 00:00:00 UTC
+++ mullvad-exclude/src/main.rs
@@ -1,7 +1,12 @@ fn main() {
 fn main() {
     #[cfg(target_os = "linux")]
     inner::main();
+    #[cfg(target_os = "freebsd")]
+    freebsd::main();
 }
+
+#[cfg(target_os = "freebsd")]
+mod freebsd;
 
 #[cfg(target_os = "linux")]
 mod inner {
