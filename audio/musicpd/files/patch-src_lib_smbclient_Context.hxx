--- src/lib/smbclient/Context.hxx.orig	2026-12-21 21:29:31 UTC
+++ src/lib/smbclient/Context.hxx
@@ -9,6 +9,7 @@
 #include <libsmbclient.h>
 
 #include <utility>
+#include <cstdio>
 
 /**
  * Wrapper for `SMBCCTX*`.
