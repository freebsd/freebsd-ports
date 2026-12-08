--- lib/cpp/src/thrift/transport/TSocket.cpp.orig	2026-05-20 20:18:23 UTC
+++ lib/cpp/src/thrift/transport/TSocket.cpp
@@ -467,7 +467,7 @@ void TSocket::local_open() {
 #else
       // to support systems with no ipv4 addresses but using "127.0.0.1" as a hostname
       // getaddrinfo() fails when AI_ADDRCONFIG is present in this situation...
-      error == EAI_NODATA || error == EAI_ADDRFAMILY
+      error == EAI_NONAME || error == EAI_ADDRFAMILY
 #endif
     ) {
     hints.ai_flags &= ~AI_ADDRCONFIG;
