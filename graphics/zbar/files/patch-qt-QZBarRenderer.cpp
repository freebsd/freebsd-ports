--- qt/QZBarRenderer.cpp.orig	2026-10-11 09:22:25 UTC
+++ qt/QZBarRenderer.cpp
@@ -10,7 +10,7 @@
 #include <QPainter>
 #include <QMutex>
 #include <QVector>
-#include <QX11Info>
+#include <QGuiApplication>
 #include <iostream>
 #include "QZBarRenderer.h"
 
@@ -68,16 +68,16 @@ class X11Renderer : public QZBarRenderer (private)
     void clear() { window.clear(); }
 
 private:
-    static void *x11Display(QWidget *widget)
+    static void *x11Display(QWidget *)
     {
-#if QT_VERSION >= 0x050000
-	if (!QX11Info::isPlatformX11())
+	if (!qGuiApp)
 	    return NULL;
 
-	return QX11Info::display();
-#else
-	return widget->x11Info().display();
-#endif
+	auto *x11 = qGuiApp->nativeInterface<QNativeInterface::QX11Application>();
+	if (!x11)
+	    return NULL;
+
+	return x11->display();
     }
 
     Window window;
@@ -188,9 +188,8 @@ QZBarRenderer *QZBarRenderer::create(int verbosity)
 
 QZBarRenderer *QZBarRenderer::create(int verbosity)
 {
-#if QT_VERSION >= 0x050000
-    if (!QX11Info::isPlatformX11())
+    if (!qGuiApp || !qGuiApp->nativeInterface<QNativeInterface::QX11Application>())
 	return new QtRenderer(verbosity);
-#endif
+
     return new X11Renderer;
 }
