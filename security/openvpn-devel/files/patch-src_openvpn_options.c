--- src/openvpn/options.c.orig	2026-12-11 15:27:46 UTC
+++ src/openvpn/options.c
@@ -230,6 +230,10 @@ static const char usage_message[] =
     "--route-table table_id : Specify a custom routing table for use with --route(-ipv6).\n"
     "                           If not specified, the id of the default routing table will be used.\n"
 #endif
+#ifdef TARGET_FREEBSD
+    "--ifconfig-table table_id : Configure the TUN/TAP interface in the specified FIB.\n"
+    "                           If not specified, the default default FIB (0) will be used.\n"
+#endif
     "--route network [netmask] [gateway] [metric] :\n"
     "                  Add route to routing table after connection\n"
     "                  is established.  Multiple routes can be specified.\n"
@@ -4993,6 +4997,16 @@ add_option(struct options *options, char *p[], bool is
         options->tuntap_options.txqueuelen = positive_atoi(p[1], msglevel);
 #else
         msg(msglevel, "--txqueuelen not supported on this OS");
+        goto err;
+#endif
+    }
+    else if (streq(p[0], "ifconfig-table") && p[1] && !p[2])
+    {
+        VERIFY_PERMISSION(OPT_P_UP);
+#ifdef TARGET_FREEBSD
+        options->tuntap_options.ifconfig_table_id = positive_atoi(p[1], msglevel);
+#else
+        msg(msglevel, "--ifconfig-table not supported on this OS");
         goto err;
 #endif
     }
