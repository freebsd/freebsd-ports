--- runtime/netns_socket.c.orig	2026-12-08 14:20:39 UTC
+++ runtime/netns_socket.c
@@ -26,6 +26,7 @@
 #include <string.h>
 #include <sys/socket.h>
 #include <sys/types.h>
+#include <unistd.h>
 
 #include "rsyslog.h"
 #include "debug.h"
