--- src/xv.c.orig	2026-02-27 17:44:50 UTC
+++ src/xv.c
@@ -3725,8 +3725,7 @@ int UncompressFile(char *name, char *uncompname, int f
 
 #ifdef MACBINARY
 /********************************/
-int RemoveMacbinary(src, dst)
-     char *src, *dst;
+int RemoveMacbinary(char *src, char *dst)
 {
   char buffer[8192]; /* XXX */
   int n, eof;
