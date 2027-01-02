--- crates/zizmor/src/main.rs.orig	2026-12-29 17:56:45 UTC
+++ crates/zizmor/src/main.rs
@@ -53,6 +53,7 @@ mod utils;
 #[cfg(all(
     not(target_family = "windows"),
     not(target_os = "openbsd"),
+    not(target_os = "freebsd"),
     any(
         target_arch = "x86_64",
         target_arch = "aarch64",
