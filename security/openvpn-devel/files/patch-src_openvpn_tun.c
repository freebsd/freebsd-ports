--- src/openvpn/tun.c.orig	2026-12-11 15:27:46 UTC
+++ src/openvpn/tun.c
@@ -1133,6 +1133,14 @@ do_ifconfig_ipv6(const struct tuntap *tt, const char *
     || defined(TARGET_FREEBSD) || defined(TARGET_DRAGONFLY)
     argv_printf(&argv, "%s %s inet6 %s/%d mtu %d up", IFCONFIG_PATH, ifname, ifconfig_ipv6_local,
                 tt->netbits_ipv6, tun_mtu);
+
+#if defined(TARGET_FREEBSD)
+    if (tt->options.ifconfig_table_id != NET_ROUTE_TABLE_DEFAULT)
+    {
+        argv_printf_cat(&argv, "fib %d", tt->options.ifconfig_table_id);
+    }
+#endif
+
     argv_msg(M_INFO, &argv);
 
     openvpn_execve_check(&argv, es, S_FATAL, "generic BSD ifconfig inet6 failed");
@@ -1491,6 +1499,13 @@ do_ifconfig_ipv4(const struct tuntap *tt, const char *
         argv_printf(&argv, "%s %s %s/%d mtu %d up", IFCONFIG_PATH, ifname, ifconfig_local, netbits,
                     tun_mtu);
     }
+
+#if defined(TARGET_FREEBSD)
+    if (tt->options.ifconfig_table_id != NET_ROUTE_TABLE_DEFAULT)
+    {
+        argv_printf_cat(&argv, "fib %d", tt->options.ifconfig_table_id);
+    }
+#endif
 
     argv_msg(M_INFO, &argv);
     openvpn_execve_check(&argv, es, S_FATAL, "FreeBSD/DragonFly ifconfig failed");
