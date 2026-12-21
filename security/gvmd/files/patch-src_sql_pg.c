--- src/sql_pg.c.orig	2026-12-17 07:17:18.000000000 -0800
+++ src/sql_pg.c	2026-12-20 20:20:47.381994000 -0800
@@ -15,7 +15,11 @@
 
 #include <arpa/inet.h>
 #include <assert.h>
+#if defined(__FreeBSD__)
+#include <sys/endian.h>
+#else
 #include <endian.h>
+#endif
 #include <errno.h>
 #include <glib.h>
 #include <gvm/base/array.h>
