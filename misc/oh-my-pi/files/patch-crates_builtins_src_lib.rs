--- crates/builtins/src/lib.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/builtins/src/lib.rs
@@ -309,6 +309,6 @@
 /// implementation.
 #[cfg(all(
 	feature = "util.procs",
-	any(target_os = "linux", target_os = "macos", target_os = "windows")
+	any(target_os = "linux", target_os = "macos", target_os = "freebsd", target_os = "windows")
 ))]
 pub use proc_snapshot::sys as proc_sys;
