--- src/openvpn/tun.h.orig	2026-12-11 15:27:46 UTC
+++ src/openvpn/tun.h
@@ -152,6 +152,13 @@ struct tuntap_options
     int txqueuelen;
 };
 
+#elif defined(TARGET_FREEBSD)
+
+struct tuntap_options
+{
+    int ifconfig_table_id;
+};
+
 #else  /* if defined(_WIN32) || defined(TARGET_ANDROID) */
 
 struct tuntap_options
