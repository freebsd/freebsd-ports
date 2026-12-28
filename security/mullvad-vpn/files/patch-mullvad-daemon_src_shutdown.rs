--- mullvad-daemon/src/shutdown.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-daemon/src/shutdown.rs
@@ -26,6 +26,13 @@ pub fn is_shutdown_user_initiated() -> bool {
         .unwrap_or(false)
 }
 
+/// The rc(8) script requests a restart, see [`install_sigusr1_shutdown_handler`], when the system is
+/// shutting down. Any other signal is sent by the user.
+#[cfg(target_os = "freebsd")]
+pub fn is_shutdown_user_initiated() -> bool {
+    true
+}
+
 /// Currently returns false all of the time to ensure that no leaks occur during shutdown.
 // !!! Read before you think of implementing shutdown detection.
 //
@@ -47,7 +54,7 @@ pub fn is_shutdown_user_initiated() -> bool {
 /// The signal handler will request [`crate::Daemon`] to shut down without tearing down the
 /// firewall. This is useful for when the daemon is expected to only be _temporarily_ shut down,
 /// such as when rebooting or updating the system.
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "freebsd"))]
 pub fn install_sigusr1_shutdown_handler(daemon: &crate::Daemon) -> Result<(), String> {
     use tokio::signal::unix::{SignalKind, signal};
 
