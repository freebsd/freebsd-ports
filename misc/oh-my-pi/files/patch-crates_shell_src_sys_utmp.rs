--- crates/shell/src/sys/utmp.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/shell/src/sys/utmp.rs
@@ -14,6 +14,10 @@
 /// changed (`_PATH_UTMPX`).
 #[cfg(all(target_os = "linux", target_env = "gnu"))]
 const UTMPX_FILE: &str = "/var/run/utmp";
+/// The utmpx file whose modification time tells zsh/watch the database
+/// changed.
+#[cfg(target_os = "freebsd")]
+const UTMPX_FILE: &str = "/var/run/utx.active";
 
 /// The login sessions and the utmpx file's mtime
 /// ([`Host::logins`](crate::bash::Host::logins)).
@@ -21,7 +25,7 @@
 /// # Errors
 /// The `stat` error of the utmpx file; `Unsupported` on platforms
 /// without a utmpx database.
-#[cfg(any(target_os = "macos", all(target_os = "linux", target_env = "gnu")))]
+#[cfg(any(target_os = "macos", target_os = "freebsd", all(target_os = "linux", target_env = "gnu")))]
 pub fn logins() -> io::Result<Logins> {
 	use std::{sync::Mutex, time::UNIX_EPOCH};
 
@@ -84,7 +88,7 @@
 ///
 /// # Errors
 /// Always `Unsupported`.
-#[cfg(not(any(target_os = "macos", all(target_os = "linux", target_env = "gnu"))))]
+#[cfg(not(any(target_os = "macos", target_os = "freebsd", all(target_os = "linux", target_env = "gnu"))))]
 pub fn logins() -> io::Result<Logins> {
 	Err(io::ErrorKind::Unsupported.into())
 }
