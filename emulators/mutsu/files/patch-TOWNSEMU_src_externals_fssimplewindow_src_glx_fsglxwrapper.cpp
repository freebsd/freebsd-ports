Fix build on FreeBSD 14.x where NULL is defined as nullptr: X11 Window
is an integer XID (unsigned long), not a pointer, so use None instead.
--- TOWNSEMU/src/externals/fssimplewindow/src/glx/fsglxwrapper.cpp.orig	2026-05-22 23:47:55 UTC
+++ TOWNSEMU/src/externals/fssimplewindow/src/glx/fsglxwrapper.cpp
@@ -339,7 +339,7 @@ int FsCheckWindowOpen(void)
 
 int FsCheckWindowOpen(void)
 {
-	if(ysXWnd!=NULL)
+	if(ysXWnd!=None)
 	{
 		return 1;
 	}
@@ -456,7 +456,7 @@ void FsPollDevice(void)
 
 void FsPollDevice(void)
 {
-	if(NULL==ysXWnd)
+	if(None==ysXWnd)
 	{
 		return;
 	}
