-- Fix Wayland native display pointer type for Qt 6.5+.
-- Qt 6.5 introduced QNativeInterface::QWaylandApplication whose display()
-- returns wl_display*, while QNativeInterface::QX11Application::display()
-- returns Display*.  The original code stored both in the same Display*
-- variable and passed the wrong type to mpv's MPV_RENDER_PARAM_WL_DISPLAY.
--- lib/media/src/mpv/mpvwidget.cpp.orig	2024-10-10 07:41:27 UTC
+++ lib/media/src/mpv/mpvwidget.cpp
@@ -54,13 +54,16 @@ void MpvWidget::initializeGL() {
     isPlatformX11 = QX11Info::isPlatformX11();
     #else
         Display *display = nullptr;
+    #if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
+        wl_display *wayland_display = nullptr;
+    #endif
         if (auto *ni = qGuiApp->nativeInterface<QNativeInterface::QX11Application>()) {
             display = ni->display();
             isPlatformX11 = true;
         }
     #if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
         else if (auto *ni = qGuiApp->nativeInterface<QNativeInterface::QWaylandApplication>()) {
-            display = ni->display();
+            wayland_display = ni->display();
             isPlatformWayland = true;
         }
     #endif
@@ -70,7 +73,9 @@ void MpvWidget::initializeGL() {
         params[2].data = (void *)display;
     } else if (isPlatformWayland) {
         params[2].type = MPV_RENDER_PARAM_WL_DISPLAY;
-        params[2].data = (void *)display;
+    #if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
+        params[2].data = (void *)wayland_display;
+    #endif
     }
 #endif
 
