--- src/GUI/ManageWindow.cpp.orig	2020-08-20 12:34:16 UTC
+++ src/GUI/ManageWindow.cpp
@@ -42,8 +42,6 @@ void ManageWindow::bringToFocus(QWidget *w) {
   w->raise();
 }
 
-#include <QDesktopWidget>
-
 void ManageWindow::moveToCenter(QWidget */*widget*/) {
 //  widget->adjustSize();
 //  widget->move(QApplication::desktop()->screen()->rect().center() - widget->rect().center());
