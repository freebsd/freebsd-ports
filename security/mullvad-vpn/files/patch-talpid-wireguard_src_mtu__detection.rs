--- talpid-wireguard/src/mtu_detection.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-wireguard/src/mtu_detection.rs
@@ -24,7 +24,7 @@ pub enum Error {
     MtuDetectionSetupSocket(#[source] io::Error),
 
     /// Failed to set buffer size
-    #[cfg(target_os = "macos")]
+    #[cfg(any(target_os = "macos", target_os = "freebsd"))]
     #[error("Failed to set buffer size")]
     MtuSetBufferSize(#[source] nix::Error),
 }
@@ -59,7 +59,7 @@ pub async fn automatic_mtu_correction(
     if verified_mtu != current_tunnel_mtu {
         log::warn!("Lowering MTU from {} to {verified_mtu}", current_tunnel_mtu);
 
-        #[cfg(any(target_os = "linux", target_os = "macos"))]
+        #[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
         talpid_net::unix::set_mtu(&iface_name, verified_mtu).map_err(Error::SetMtu)?;
         #[cfg(windows)]
         set_mtu_windows(verified_mtu, iface_name, ipv6).map_err(Error::SetMtu)?;
@@ -111,7 +111,7 @@ async fn detect_mtu(
     // detection to set a low value. Here we manually increase this value, which fixes
     // the problem.
     // NOTE: If pings drop on other unix platforms too, then enable this fix for them
-    #[cfg(target_os = "macos")]
+    #[cfg(any(target_os = "macos", target_os = "freebsd"))]
     {
         use nix::sys::socket::{setsockopt, sockopt};
         use std::os::fd::BorrowedFd;
