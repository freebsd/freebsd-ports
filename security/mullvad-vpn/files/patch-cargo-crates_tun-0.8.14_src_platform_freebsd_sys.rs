--- cargo-crates/tun-0.8.14/src/platform/freebsd/sys.rs.orig	2006-07-24 01:21:28 UTC
+++ cargo-crates/tun-0.8.14/src/platform/freebsd/sys.rs
@@ -47,6 +47,8 @@ pub struct ifaliasreq {
 // 	pub ifra_vhid:c_int
 // }
 
+ioctl_write_ptr!(tunsifhead, b't', 96, c_int);
+
 ioctl_write_ptr!(siocsifflags, b'i', 16, ifreq);
 ioctl_readwrite!(siocgifflags, b'i', 17, ifreq);
 
