--- src/gui_and_draw/ResultsChooserScreen.cpp.orig	2026-12-06 16:02:39 UTC
+++ src/gui_and_draw/ResultsChooserScreen.cpp
@@ -15,6 +15,11 @@
 
 #include <algorithm>
 
+#ifdef nitems
+// Avoid collision with FreeBSD's nitems() macro from sys/param.h
+#undef nitems
+#endif
+
 ResultsChooserScreen::ResultsChooserScreen( ScreenMgr* mgr ) : BasicScreen( mgr, 500, 400, "Choose Results", "ResultsViewer.html" )
 {
     m_MainLayout.SetGroupAndScreen( m_FLTK_Window, this );
