--- misc/credentials.c.orig	2026-12-20 20:34:02.792085000 -0800
+++ misc/credentials.c	2026-12-20 20:35:40.854944000 -0800
@@ -13,8 +13,13 @@
 #include "base/hosts.h"
 #include "base/networking.h"
 #include "scanneraux.h"
-
+#if defined(__FreeBSD__)
+#include <sys/types.h>
+#include <sys/socket.h>
+#include <netinet/in.h>
+#else
 #include <arpa/inet.h>
+#endif
 #include <cjson/cJSON.h>
 #include <ctype.h>
 #include <glib.h>
