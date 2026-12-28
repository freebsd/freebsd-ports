--- talpid-net/src/unix.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-net/src/unix.rs
@@ -1,4 +1,4 @@
-#![cfg(any(target_os = "linux", target_os = "macos"))]
+#![cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 
 use std::ffi::c_uint;
 use std::io;
@@ -83,7 +83,7 @@ impl IfReq {
     fn set_mtu(mut self, mtu: u16) -> Result<(), io::Error> {
         self.interface_request.ifr_ifru.ifru_mtu = i32::from(mtu);
         let socket = self.socket.as_raw_fd();
-        #[cfg(target_os = "macos")]
+        #[cfg(any(target_os = "macos", target_os = "freebsd"))]
         const SIOCSIFMTU: u64 = 0x80206934;
         #[cfg(target_os = "linux")]
         const SIOCSIFMTU: libc::c_ulong = libc::SIOCSIFMTU;
@@ -105,7 +105,7 @@ impl IfReq {
     // SIOCGIFMTU in a trenchcoat.
     fn get_mtu(self) -> Result<u16, io::Error> {
         let socket = self.socket.as_raw_fd();
-        #[cfg(target_os = "macos")]
+        #[cfg(any(target_os = "macos", target_os = "freebsd"))]
         const SIOCGIFMTU: u64 = 0xc0206933;
         #[cfg(target_os = "linux")]
         const SIOCGIFMTU: libc::c_ulong = libc::SIOCSIFMTU;
