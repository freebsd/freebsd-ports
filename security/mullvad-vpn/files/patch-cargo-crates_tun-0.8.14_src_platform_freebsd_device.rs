--- cargo-crates/tun-0.8.14/src/platform/freebsd/device.rs.orig	2006-07-24 01:21:28 UTC
+++ cargo-crates/tun-0.8.14/src/platform/freebsd/device.rs
@@ -117,11 +117,16 @@ impl Device {
                 }
             };
 
+            // Without this mode, tun(4) only supports IPv4.
+            if let Err(err) = tunsifhead(tun.as_raw_fd(), &1) {
+                return Err(std::io::Error::from(err).into());
+            }
+
             let mtu = config.mtu.unwrap_or(crate::DEFAULT_MTU);
 
             Device {
                 tun_name,
-                tun: Tun::new(tun, mtu, false),
+                tun: Tun::new(tun, mtu, true),
                 ctl,
                 route: None,
             }
