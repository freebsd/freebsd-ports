--- tools/source/inet/hostfilter.cxx.orig	2026-12-16 22:00:48 UTC
+++ tools/source/inet/hostfilter.cxx
@@ -27,6 +27,7 @@
 #else
 #include <arpa/inet.h>
 #include <netinet/in.h>
+#include <sys/socket.h>
 #endif
 
 namespace
