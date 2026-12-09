-- Guard MainWindow::hideToolbar() against a null toolbar pointer.
-- Qt 6 sends a QHideEvent to a QStackedWidget child as soon as it is added,
-- even before the child is visible.  MediaView::hideEvent() calls
-- MainWindow::hideToolbar() during MainWindow construction, but the toolbar
-- has not been created yet at that point, so the unconditional hide() call
-- dereferences a null pointer.

--- src/mainwindow.cpp.orig	2026-12-09 18:50:44 UTC
+++ src/mainwindow.cpp
@@ -1026,7 +1026,7 @@ void MainWindow::hideToolbar() {
 #ifdef APP_MAC
     mac::showToolBar(winId(), false);
 #else
-    toolbar->hide();
+    if (toolbar) toolbar->hide();
 #endif
 }
 
