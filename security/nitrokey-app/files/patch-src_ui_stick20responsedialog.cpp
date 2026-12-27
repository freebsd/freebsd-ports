--- src/ui/stick20responsedialog.cpp.orig	2020-08-20 12:34:16 UTC
+++ src/ui/stick20responsedialog.cpp
@@ -22,7 +22,6 @@
 
 #include <QStyle>
 #include <QDateTime>
-#include <QDesktopWidget>
 #include <QTimer>
 #include <QGraphicsScene>
 
@@ -58,7 +57,7 @@ void Stick20ResponseDialog::center_window() {
 
 void Stick20ResponseDialog::center_window() {
   setGeometry(QStyle::alignedRect(Qt::LeftToRight, Qt::AlignCenter, size(),
-                                  QApplication::desktop()->availableGeometry()));
+                                  QGuiApplication::primaryScreen()->availableGeometry()));
 }
 
 void Stick20ResponseDialog::set_window_type(Type type, bool no_debug, QString text) {
