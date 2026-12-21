--- src/manage_alerts.c.orig	2026-12-17 07:17:18.000000000 -0800
+++ src/manage_alerts.c	2026-12-20 20:18:29.895381000 -0800
@@ -25,7 +25,11 @@
 #include "manage_users.h"
 
 #include <assert.h>
+#if defined(__FreeBSD__)
+#include <unistd.h>
+#else
 #include <bsd/unistd.h>
+#endif
 #include <glib/gstdio.h>
 #include <grp.h>
 #include <pwd.h>
@@ -1042,7 +1046,11 @@
     }
 
   cmd = (gchar **) g_malloc (6 * sizeof (gchar *));
+#if defined(__FreeBSD__)
+  cmd[0] = g_strdup ("/usr/local/bin/wget");
+#else
   cmd[0] = g_strdup ("/usr/bin/wget");
+#endif
   cmd[1] = g_strdup ("-O");
   cmd[2] = g_strdup ("-");
   cmd[3] = g_strdup ("--");
