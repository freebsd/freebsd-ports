--- mullvad-paths/src/logs.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-paths/src/logs.rs
@@ -40,7 +40,7 @@ pub fn frontend_log_dir() -> Result<PathBuf> {
 pub fn frontend_log_dir() -> Result<PathBuf> {
     use crate::Error;
     let mullvad_dir = cfg_select! {
-        any(target_os = "linux", target_os = "windows") => { "Mullvad VPN/logs" }
+        any(target_os = "linux", target_os = "windows", target_os = "freebsd") => { "Mullvad VPN/logs" }
         target_os = "macos" => { "Library/Logs/Mullvad VPN" }
     };
     local_log_dir()
@@ -53,7 +53,7 @@ fn local_log_dir() -> std::io::Result<PathBuf> {
     // NOTE: These invocations to different `dirs` functions is due to Electron's app.getPath API:
     // https://www.electronjs.org/docs/latest/api/app#appgetpathname.
     cfg_select! {
-        target_os = "linux" => { dirs::config_local_dir() }
+        any(target_os = "linux", target_os = "freebsd") => { dirs::config_local_dir() }
         target_os = "macos" => { dirs::home_dir() }
         target_os = "windows" => { dirs::data_local_dir() }
     }
