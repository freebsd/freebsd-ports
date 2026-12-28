--- mullvad-daemon/src/main.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-daemon/src/main.rs
@@ -14,14 +14,14 @@ mod cli;
 static GLOBAL: tikv_jemallocator::Jemalloc = tikv_jemallocator::Jemalloc;
 
 mod cli;
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "freebsd"))]
 mod early_boot_firewall;
 #[cfg(target_os = "macos")]
 mod macos_launch_daemon;
 #[cfg(windows)]
 mod system_service;
 
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "freebsd"))]
 const EARLY_BOOT_LOG_FILENAME: &str = "early-boot-fw.log";
 
 fn main() {
@@ -72,7 +72,7 @@ async fn run() -> Result<(), String> {
             run_standalone(log_dir, log_handle).await
         }
 
-        #[cfg(target_os = "linux")]
+        #[cfg(any(target_os = "linux", target_os = "freebsd"))]
         cli::Command::InitializeEarlyBootFirewall => {
             init_early_boot_logging(config).ok();
 
@@ -132,7 +132,7 @@ fn init_daemon_logging(
 }
 
 /// Initialize logging to stderr and to the [`EARLY_BOOT_LOG_FILENAME`]
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "freebsd"))]
 fn init_early_boot_logging(config: &cli::Config) -> Result<logging::LogHandle, String> {
     let log_file_location = get_log_dir(config)
         .ok()
@@ -205,11 +205,11 @@ async fn run_standalone(
 
     let daemon = create_daemon(log_dir, log_handle).await?;
 
-    #[cfg(target_os = "linux")]
+    #[cfg(any(target_os = "linux", target_os = "freebsd"))]
     mullvad_daemon::shutdown::install_sigusr1_shutdown_handler(&daemon)?;
 
     let shutdown_handle = daemon.shutdown_handle();
-    #[cfg(any(target_os = "linux", target_os = "macos"))]
+    #[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
     mullvad_daemon::shutdown::set_shutdown_signal_handler(move || {
         shutdown_handle.shutdown(mullvad_daemon::shutdown::is_shutdown_user_initiated())
     })
