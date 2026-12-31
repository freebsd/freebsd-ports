--- tvision/classes/tvintl.cc.orig	2026-12-31 09:29:53 UTC
+++ tvision/classes/tvintl.cc
@@ -26,6 +26,8 @@
 
 #ifdef HAVE_INTL_SUPPORT
 
+#include <libintl.h>
+
 #define Uses_TVCodePage
 class TVPartitionTree556;
 #include <tv/codepage.h>
