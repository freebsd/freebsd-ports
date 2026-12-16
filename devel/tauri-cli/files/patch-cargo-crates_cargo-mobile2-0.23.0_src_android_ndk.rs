-- Provide an Android NDK host tag for FreeBSD so cargo-mobile2 compiles on
-- FreeBSD even though the Android NDK does not officially support it.
--- cargo-crates/cargo-mobile2-0.23.0/src/android/ndk.rs.orig	2006-07-24 01:21:28 UTC
+++ cargo-crates/cargo-mobile2-0.23.0/src/android/ndk.rs
@@ -30,6 +30,11 @@ pub fn host_tag() -> &'static str {
     "linux-x86_64"
 }
 
+#[cfg(target_os = "freebsd")]
+pub fn host_tag() -> &'static str {
+    "freebsd-x86_64"
+}
+
 #[cfg(all(windows, target_pointer_width = "32"))]
 pub fn host_tag() -> &'static str {
     "windows"
