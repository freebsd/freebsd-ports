
  * Do not mask libc's getenv, and make it's requirement explicit

--- tvision/compat/getopt.c.orig	2026-12-31 09:29:34 UTC
+++ tvision/compat/getopt.c
@@ -24,6 +24,7 @@
 
 
 #include <cl/needs.h>
+#include <stdlib.h>
 
 #ifdef NEEDS_GETOPT
 
@@ -219,7 +220,7 @@ static enum
 /* Avoid depending on library functions or files
    whose names are inconsistent.  */
 
-char *getenv ();
+/* char *getenv (); */
 
 static char *
 my_index (str, chr)
