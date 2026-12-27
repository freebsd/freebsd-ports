--- panel-plugin/wi_bsd.c.orig	2026-12-23 12:47:30 UTC
+++ panel-plugin/wi_bsd.c
@@ -32,6 +32,8 @@
 
 #if defined(__NetBSD__) || defined(__FreeBSD__) || defined(__FreeBSD_kernel__) || defined(__OpenBSD__) 
 
+#include <glib.h>
+
 #include <sys/types.h>
 #include <sys/cdefs.h>
 #include <sys/param.h>
