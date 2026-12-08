--- runtime/bin/socket_base_linux.h.orig	2026-12-08 08:01:08 UTC
+++ runtime/bin/socket_base_linux.h
@@ -11,6 +11,7 @@
 
 #include <arpa/inet.h>
 #include <netdb.h>
+#include <netinet/in.h>
 #include <sys/socket.h>
 #include <sys/un.h>
 
