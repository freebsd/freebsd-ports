--- talpid-wireguard/src/lib.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-wireguard/src/lib.rs
@@ -679,7 +679,7 @@ impl WireguardMonitor {
         }
     }
 
-    #[cfg(target_os = "macos")]
+    #[cfg(any(target_os = "macos", target_os = "freebsd"))]
     fn open_tunnel(
         runtime: tokio::runtime::Handle,
         config: &Config,
@@ -1049,7 +1049,12 @@ pub enum TunnelError {
     SetConfigError,
 
     /// Failed to duplicate tunnel file descriptor for wireguard-go
-    #[cfg(any(target_os = "linux", target_os = "macos", target_os = "android"))]
+    #[cfg(any(
+        target_os = "linux",
+        target_os = "macos",
+        target_os = "android",
+        target_os = "freebsd"
+    ))]
     #[error("Failed to duplicate tunnel file descriptor for wireguard-go")]
     FdDuplicationError(#[source] nix::Error),
 
@@ -1131,7 +1136,7 @@ async fn get_route_mtu(
 }
 
 /// Get MTU based on the physical interface route
-#[cfg(any(target_os = "macos", target_os = "android"))]
+#[cfg(any(target_os = "macos", target_os = "android", target_os = "freebsd"))]
 #[expect(clippy::unused_async, unused_variables)]
 async fn get_route_mtu(
     params: &TunnelParameters,
