--- mullvad-leak-checker/src/lib.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-leak-checker/src/lib.rs
@@ -1,3 +1,6 @@
+// Leak tests are not supported on FreeBSD.
+#![cfg_attr(target_os = "freebsd", allow(dead_code))]
+
 use std::{fmt, net::IpAddr};
 
 pub mod traceroute;
