--- cargo-crates/ring-0.17.13/src/cpu/arm.rs.orig	2006-07-24 01:21:28 UTC
+++ cargo-crates/ring-0.17.13/src/cpu/arm.rs
@@ -49,6 +49,9 @@ cfg_if::cfg_if! {
     } else if #[cfg(all(all(target_arch = "aarch64", target_endian = "little"), target_os = "fuchsia"))] {
         mod fuchsia;
         use fuchsia as detect;
+    } else if #[cfg(target_os = "freebsd")] {
+        mod freebsd;
+        use freebsd as detect;
     } else if #[cfg(any(target_os = "android", target_os = "linux"))] {
         mod linux;
         use linux as detect;
