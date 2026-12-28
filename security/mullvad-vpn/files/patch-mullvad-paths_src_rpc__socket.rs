--- mullvad-paths/src/rpc_socket.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-paths/src/rpc_socket.rs
@@ -7,7 +7,7 @@ pub fn get_rpc_socket_path() -> PathBuf {
     }
 }
 
-#[cfg(any(target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 pub fn get_default_rpc_socket_path() -> PathBuf {
     PathBuf::from("/var/run/mullvad-vpn")
 }
