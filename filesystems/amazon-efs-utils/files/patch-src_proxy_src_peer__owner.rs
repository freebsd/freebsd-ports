--- src/proxy/src/peer_owner.rs.orig
+++ src/proxy/src/peer_owner.rs
@@ -1,8 +1,8 @@
 //! Admit only the local kernel NFS client on the efs-proxy loopback port.
 //!
 //! The kernel client's socket is owned by uid 0. The owner is read with INET_DIAG on
-//! Linux and the `net.inet.tcp.pcblist_n` sysctl on macOS; an owner that cannot be
-//! read is rejected.
+//! Linux, the `net.inet.tcp.pcblist_n` sysctl on macOS and the `net.inet.tcp.getcred`
+//! sysctl on FreeBSD; an owner that cannot be read is rejected.
 
 use std::io;
 #[cfg(target_os = "linux")]
@@ -11,6 +11,8 @@ use std::net::SocketAddr;
 #[cfg(target_os = "linux")]
 use std::os::fd::RawFd;
 
+#[cfg(target_os = "freebsd")]
+mod getcred;
 #[cfg(any(target_os = "macos", test))]
 mod pcblist;
 
@@ -19,7 +21,9 @@ mod pcblist;
 const OWNER_SOURCE: &str = "INET_DIAG";
 #[cfg(target_os = "macos")]
 const OWNER_SOURCE: &str = "net.inet.tcp.pcblist_n";
-#[cfg(not(any(target_os = "linux", target_os = "macos")))]
+#[cfg(target_os = "freebsd")]
+const OWNER_SOURCE: &str = "net.inet.tcp.getcred";
+#[cfg(not(any(target_os = "linux", target_os = "macos", target_os = "freebsd")))]
 const OWNER_SOURCE: &str = "the socket owner lookup";
 
 #[cfg(target_os = "linux")]
@@ -42,7 +46,7 @@ const INET_DIAG_NOCOOKIE: u32 = 0xffff_ffff;
 /// The owner of a live TCP socket.
 #[derive(Debug, Clone, Copy, PartialEq, Eq)]
 pub struct SocketOwner {
-    /// The socket credential's uid: `idiag_uid` on Linux, `so_uid` on macOS.
+    /// The socket credential's uid: `idiag_uid` on Linux, `so_uid` on macOS, `cr_uid` on FreeBSD.
     pub uid: u32,
 }
 
@@ -93,8 +97,14 @@ fn socket_owner(peer: SocketAddr, listen: SocketAddr) -> io::Result<Option<Socke
     pcblist::socket_owner(peer, listen)
 }
 
+/// Look up the TCP socket from `peer` to `listen`. `Ok(None)` means no such socket.
+#[cfg(target_os = "freebsd")]
+fn socket_owner(peer: SocketAddr, listen: SocketAddr) -> io::Result<Option<SocketOwner>> {
+    getcred::socket_owner(peer, listen)
+}
+
 /// No owner lookup on this platform, so every peer is rejected.
-#[cfg(not(any(target_os = "linux", target_os = "macos")))]
+#[cfg(not(any(target_os = "linux", target_os = "macos", target_os = "freebsd")))]
 fn socket_owner(_peer: SocketAddr, _listen: SocketAddr) -> io::Result<Option<SocketOwner>> {
     Err(io::Error::new(
         io::ErrorKind::Unsupported,
