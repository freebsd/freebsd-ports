
  * Do not mask libc's getenv, and make it's requirement explicit

--- tvision/compat/getopt1.c.orig	2026-12-31 09:29:24 UTC
+++ tvision/compat/getopt1.c
@@ -19,6 +19,7 @@
    Foundation, 675 Mass Ave, Cambridge, MA 02139, USA.  */
 
 #include <cl/needs.h>
+#include <stdlib.h>
 
 #ifdef NEEDS_GETOPT
 
@@ -50,7 +51,7 @@
 #if defined(__GNU_LIBRARY__) || defined(TVOS_Win32)
 #include <stdlib.h>
 #else
-char *getenv ();
+/* char *getenv (); */
 #endif
 
 #ifndef	NULL
