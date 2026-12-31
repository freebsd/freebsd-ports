--- src/xvvd.c.orig	2026-02-27 17:44:50 UTC
+++ src/xvvd.c
@@ -418,8 +418,7 @@ VD_MKVDIR_ERR:
 }
 
 #ifdef VIRTUAL_TD
-void Mkvdir_force(dir)
-char *dir;
+void Mkvdir_force(char *dir)
 {
     char tmp[MAXPATHLEN+1];
 
@@ -1157,6 +1156,8 @@ static void HUPhandler(XtPointer dummy, XtSignalId* Id
     unblock_signal(SIGHUP, mask);
 }
 
+int InSignal = 0;
+
 static void vd_handler(int sig)
 {
     UsedSignal = sig;
@@ -1170,6 +1171,7 @@ static void INThandler(XtPointer dummy, XtSignalId* Id
 
     block_signal(UsedSignal);
 
+    InSignal = 1;
     Quit(1); /*exit(1);*/
 }
 
