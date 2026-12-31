--- src/xvdir.c.orig	2026-02-27 17:44:50 UTC
+++ src/xvdir.c
@@ -2860,8 +2860,7 @@ void pic2_KillNullFile(FILE *fp)
 #ifdef HAVE_MGCSFX
 /**** Stuff for MGCSFX Dialog box ****/
 /***************************************/
-int OpenOutFileDesc(filename)
-    char *filename;
+int OpenOutFileDesc(char *filename)
 {
   /* opens file for output.  does various error handling bits.  Returns
      an open file pointer if success, NULL if failure */
