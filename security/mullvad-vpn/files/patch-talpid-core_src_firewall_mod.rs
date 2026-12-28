--- talpid-core/src/firewall/mod.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-core/src/firewall/mod.rs
@@ -17,6 +17,10 @@ cfg_if::cfg_if! {
         /// Firewall implementation for macOS
         mod macos;
         use macos as imp;
+    } else if #[cfg(target_os = "freebsd")] {
+        /// Firewall implementation for FreeBSD
+        mod freebsd;
+        use freebsd as imp;
     } else if #[cfg(target_os = "linux")] {
         /// Firewall implementation for desktop Linux
         pub mod linux;
@@ -35,19 +39,19 @@ pub use self::imp::Error;
 
 pub use self::imp::Error;
 
-#[cfg(any(target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 const IPV6_LINK_LOCAL: Ipv6Network =
     Ipv6Network::new_checked(Ipv6Addr::new(0xfe80, 0, 0, 0, 0, 0, 0, 0), 10).unwrap();
 /// The allowed target addresses of outbound DHCPv6 requests
-#[cfg(any(target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 const DHCPV6_SERVER_ADDRS: [Ipv6Addr; 2] = [
     Ipv6Addr::new(0xff02, 0, 0, 0, 0, 0, 1, 2),
     Ipv6Addr::new(0xff05, 0, 0, 0, 0, 0, 1, 3),
 ];
 
-#[cfg(any(target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 const ROUTER_SOLICITATION_OUT_DST_ADDR: Ipv6Addr = Ipv6Addr::new(0xff02, 0, 0, 0, 0, 0, 0, 2);
-#[cfg(any(target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 const SOLICITED_NODE_MULTICAST: Ipv6Network =
     Ipv6Network::new_checked(Ipv6Addr::new(0xff02, 0, 0, 0, 0, 1, 0xFF00, 0), 104).unwrap();
 const LOOPBACK_NETS: [IpNetwork; 2] = [
