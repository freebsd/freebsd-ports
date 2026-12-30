--- vchkpw.c.orig
+++ vchkpw.c
@@ -436,7 +436,7 @@
     /* Check CRAM-MD5 auth */
     if (ConnType == SMTP_CONN) {
       /* printf("vchkpw: smtp auth\n"); */
-      cramaccepted = authcram(ThePass, TheChallenge, vpw->pw_clear_passwd);
+      cramaccepted = authcram(TheChallenge, ThePass, vpw->pw_clear_passwd);
       if (cramaccepted == 0) strcpy(AuthType, "CRAM-MD5");
     }
 
