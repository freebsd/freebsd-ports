--- src/uct/ib/base/ib_device.h.orig	2026-12-07 02:54:17 UTC
+++ src/uct/ib/base/ib_device.h
@@ -23,8 +23,13 @@
 #include <ucs/time/time.h>
 
 #include <endian.h>
-#include <linux/ip.h>
-
+#if defined(__linux__)
+#  include <linux/ip.h>
+#  include <linux/ipv6.h>
+#else
+#  include <netinet/ip.h>
+#  include <netinet/ip6.h>
+#endif
 
 #define UCT_IB_QPN_ORDER                  24  /* How many bits can be an IB QP number */
 #define UCT_IB_UIDX_SHIFT                 8   /* BE uidx shift */
