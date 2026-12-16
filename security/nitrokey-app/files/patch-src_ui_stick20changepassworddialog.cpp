--- src/ui/stick20changepassworddialog.cpp.orig	2020-08-20 12:34:16 UTC
+++ src/ui/stick20changepassworddialog.cpp
@@ -129,7 +129,6 @@ int DialogChangePassword::exec() {
   return QDialog::exec();
 }
 
-#include <QDesktopWidget>
 void DialogChangePassword::InitData(void) {
   moveWindowToCenter();
 
@@ -192,9 +191,9 @@ void DialogChangePassword::moveWindowToCenter() {// ce
 }
 
 void DialogChangePassword::moveWindowToCenter() {// center the password window
-  QDesktopWidget *desktop = QApplication::desktop();
+  QScreen *screen = QGuiApplication::primaryScreen();
   setGeometry(
-      QStyle::alignedRect(Qt::LeftToRight, Qt::AlignCenter, size(), desktop->availableGeometry()));
+      QStyle::alignedRect(Qt::LeftToRight, Qt::AlignCenter, size(), screen->availableGeometry()));
 }
 
 void DialogChangePassword::_changePassword(void) {
