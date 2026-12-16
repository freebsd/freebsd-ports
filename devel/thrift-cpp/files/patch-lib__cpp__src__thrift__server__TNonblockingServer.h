--- lib/cpp/src/thrift/server/TNonblockingServer.h.orig	2026-09-18 06:58:00 UTC
+++ lib/cpp/src/thrift/server/TNonblockingServer.h
@@ -45,6 +45,9 @@
 #include <event2/event_compat.h>
 #include <event2/event_struct.h>
 
+#include <sys/types.h>
+#include <sys/socket.h>
+
 namespace apache {
 namespace thrift {
 namespace server {
