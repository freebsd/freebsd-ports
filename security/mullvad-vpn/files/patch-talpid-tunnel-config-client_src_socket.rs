--- talpid-tunnel-config-client/src/socket.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-tunnel-config-client/src/socket.rs
@@ -15,6 +15,7 @@ mod sys {
 mod sys {
     use super::*;
 
+    #[cfg(not(target_os = "freebsd"))]
     use nix::sys::socket::{setsockopt, sockopt::TcpMaxSeg};
     use std::os::fd::AsFd;
 
@@ -45,9 +46,33 @@ mod sys {
     fn try_set_tcp_sock_mtu(sock: &impl AsFd) {
         let mss = u32::from(desired_mss());
         log::debug!("Tunnel config TCP socket MSS: {mss}");
-        if let Err(e) = setsockopt(sock, TcpMaxSeg, &mss) {
+        if let Err(e) = set_mss(sock, mss) {
             log::error!("Failed to set MSS on tunnel config TCP socket: {e}");
         };
+    }
+
+    #[cfg(not(target_os = "freebsd"))]
+    fn set_mss(sock: &impl AsFd, mss: u32) -> nix::Result<()> {
+        setsockopt(sock, TcpMaxSeg, &mss)
+    }
+
+    /// `nix` only supports reading this option on FreeBSD.
+    #[cfg(target_os = "freebsd")]
+    fn set_mss(sock: &impl AsFd, mss: u32) -> nix::Result<()> {
+        use nix::{errno::Errno, libc};
+        use std::os::fd::AsRawFd;
+
+        // SAFETY: `mss` is valid for reads of the given length.
+        let result = unsafe {
+            libc::setsockopt(
+                sock.as_fd().as_raw_fd(),
+                libc::IPPROTO_TCP,
+                libc::TCP_MAXSEG,
+                (&raw const mss).cast(),
+                size_of_val(&mss) as libc::socklen_t,
+            )
+        };
+        Errno::result(result).map(drop)
     }
 
     const fn desired_mss() -> u16 {
