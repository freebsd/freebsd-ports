--- src/xvpbm.c.orig	2026-02-27 17:44:50 UTC
+++ src/xvpbm.c
@@ -116,10 +116,7 @@ reselect:
 
 /*******************************************/
 #ifdef HAVE_MGCSFX
-int LoadPBM(fname, pinfo, fd)
-     char    *fname;
-     PICINFO *pinfo;
-     int      fd;
+int LoadPBM(char *fname, PICINFO *pinfo, int fd)
 #else
 int LoadPBM(char *fname, PICINFO *pinfo)
 #endif /* HAVE_MGCSFX */
