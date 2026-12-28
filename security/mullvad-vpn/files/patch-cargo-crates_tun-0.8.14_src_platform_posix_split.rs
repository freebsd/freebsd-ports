--- cargo-crates/tun-0.8.14/src/platform/posix/split.rs.orig	2006-07-24 01:21:28 UTC
+++ cargo-crates/tun-0.8.14/src/platform/posix/split.rs
@@ -46,11 +46,11 @@ pub(crate) fn generate_packet_information(
     #[cfg(target_vendor = "apple")]
     const TUN_PROTO_IP4: [u8; PIL] = (libc::AF_INET as u32).to_be_bytes();
 
-    // FIXME: Currently, the FreeBSD we test (FreeBSD-14.0-RELEASE) seems to have no PI. Here just a dummy.
+    // The address family precedes each packet in the `TUNSIFHEAD` mode.
     #[cfg(target_os = "freebsd")]
-    const TUN_PROTO_IP6: [u8; PIL] = 0x86DD_u32.to_be_bytes();
+    const TUN_PROTO_IP6: [u8; PIL] = (libc::AF_INET6 as u32).to_be_bytes();
     #[cfg(target_os = "freebsd")]
-    const TUN_PROTO_IP4: [u8; PIL] = 0x0800_u32.to_be_bytes();
+    const TUN_PROTO_IP4: [u8; PIL] = (libc::AF_INET as u32).to_be_bytes();
 
     #[cfg(unix)]
     if _packet_information {
