--- cargo-crates/pam-bindings-0.4.0/src/lib.rs.orig	2026-12-20 10:54:57 UTC
+++ cargo-crates/pam-bindings-0.4.0/src/lib.rs
@@ -51,11 +51,6 @@
     improper_ctypes_definitions
 )]
 
-#[cfg(not(target_os = "linux"))]
-compile_error!(
-    "pam-bindings only supports Linux-PAM. Please open an issue if you'd like support for other platforms."
-);
-
 pub mod constants;
 pub mod conv;
 pub mod items;
