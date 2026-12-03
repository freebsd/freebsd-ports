Fix build with PySide 6.12.x

Backported from:
https://github.com/FreeCAD/FreeCAD/commit/636365fd4a30e017c76ef6a44cf045e77ec5e632

--- src/Gui/PythonWrapper.cpp.orig	2026-11-26 04:23:12 UTC
+++ src/Gui/PythonWrapper.cpp
@@ -121,6 +121,9 @@
 
 #ifdef HAVE_PYSIDE
 # include <signalmanager.h>
+#if __has_include(<pyobjectwrapper.h>)
+#  include <pyobjectwrapper.h>
+# endif
 #endif  // HAVE_PYSIDE
 
 //-----------------------------------------------------------------------------
