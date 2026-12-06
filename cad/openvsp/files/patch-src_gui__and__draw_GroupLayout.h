--- src/gui_and_draw/GroupLayout.h.orig	2026-12-06 16:28:30 UTC
+++ src/gui_and_draw/GroupLayout.h
@@ -10,6 +10,11 @@
 #define GROUPLAYOUT__INCLUDED_
 #include "Cartesian.H"
 
+#ifdef nitems
+// Avoid collision with FreeBSD's nitems() macro from sys/param.h
+#undef nitems
+#endif
+
 #include <FL/Fl_Box.H>
 #include <FL/Fl_Check_Browser.H>
 #include <FL/Fl_Round_Button.H>
