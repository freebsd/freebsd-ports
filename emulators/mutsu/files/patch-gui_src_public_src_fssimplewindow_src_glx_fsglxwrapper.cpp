Fix build on FreeBSD 14.x where NULL is defined as nullptr: X11 Window
is an integer XID (unsigned long), not a pointer, so use None instead.
--- gui/src/public/src/fssimplewindow/src/glx/fsglxwrapper.cpp.orig	2026-04-24 20:41:13 UTC
+++ gui/src/public/src/fssimplewindow/src/glx/fsglxwrapper.cpp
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
