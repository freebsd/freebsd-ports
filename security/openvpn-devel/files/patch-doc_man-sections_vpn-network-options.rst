--- doc/man-sections/vpn-network-options.rst.orig	2026-12-13 14:53:46 UTC
+++ doc/man-sections/vpn-network-options.rst
@@ -304,6 +304,17 @@ --ifconfig-nowarn
   which occasionally annoy more experienced users by triggering "false
   positive" warnings.
 
+--ifconfig-table id
+  Specify the FIB number to assign to the tunnel interface.
+  By default, the tunnel interface is assigned to the default
+  FIB (0), regardless of the FIB OpenVPN runs in.
+
+  On FreeBSD, the table id corresponds to the FIB number.
+  This option is currently FreeBSD port-specific and is not
+  part of upstream OpenVPN.
+
+  (Supported on FreeBSD only, on other platforms this is a no-op).
+
 --lladdr address
   Specify the link layer address, more commonly known as the MAC address.
   Only applied to TAP devices.
