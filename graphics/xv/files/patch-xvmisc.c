--- src/xvmisc.c.orig	2026-02-27 17:44:50 UTC
+++ src/xvmisc.c
@@ -492,6 +492,7 @@ void FatalError (const char *identifier)
 }
 
 
+extern int InSignal;
 /***********************************/
 void Quit(int i)
 {
@@ -588,6 +589,7 @@ void Quit(int i)
     }
   }
 
+  if (InSignal == 0)
   XSync(theDisp, False);
   exit(i);
 }
