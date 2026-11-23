Fix build on FreeBSD 14.x where NULL is defined as nullptr: X11 Window
is an integer XID (unsigned long), not a pointer, so use None instead.
--- gui/src/public/src/yssystemfont/src/linux/ysunixsystemfont.cpp.orig	2026-04-24 20:41:13 UTC
+++ gui/src/public/src/yssystemfont/src/linux/ysunixsystemfont.cpp
@@ -66,7 +66,7 @@ YsSystemFontCache::InternalData::InternalData()
 	}
 
 	dsp=NULL;
-	rootWin=NULL;
+	rootWin=None;
 	fontSet=NULL;
 
 	dsp=XOpenDisplay(NULL);
