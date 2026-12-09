--- plugins/imkafka/imkafka.c.orig	2026-12-08 14:20:39 UTC
+++ plugins/imkafka/imkafka.c
@@ -29,6 +29,7 @@
     #define _GNU_SOURCE /* for timegm */
 #endif
 #define _XOPEN_SOURCE 700 /* for strptime */
+#define __BSD_VISIBLE 1	  /* for uint typedef */
 #include "config.h"
 #include <stdio.h>
 #include <stdarg.h>
