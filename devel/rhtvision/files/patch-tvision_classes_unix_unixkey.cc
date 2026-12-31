--- tvision/classes/unix/unixkey.cc.orig	2026-12-31 08:15:36 UTC
+++ tvision/classes/unix/unixkey.cc
@@ -22,6 +22,7 @@ key, Shift+(Inset,End,Home,PgUp,PgDn,Delete,Arrows,etc
 key, Shift+(Inset,End,Home,PgUp,PgDn,Delete,Arrows,etc.) and more.
 
 *****************************************************************************/
+#include <termios.h>
 #include <tv/configtv.h>
 
 #define Uses_stdio
