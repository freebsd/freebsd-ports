--- src/tools/pgproto/main.c.orig	2026-12-25 02:44:23 UTC
+++ src/tools/pgproto/main.c
@@ -26,6 +26,7 @@
 #include <stdbool.h>
 #include <netdb.h>
 #include <arpa/inet.h>
+#include <netinet/in.h>
 #include <netinet/tcp.h>
 #include <sys/socket.h>
 #include <sys/un.h>
