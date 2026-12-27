--- src/ui/poweroffdialog.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/ui/poweroffdialog.cpp
@@ -18,7 +18,7 @@
 #include <QMessageBox>
 #include <QTimer>
 #include <QApplication>
-#include <QDesktopWidget>
+#include <QScreen>
 #include "poweroffdialog.h"
 #include "ui_poweroffdialog.h"
 #include "services/powermanagement.h"
@@ -93,7 +93,7 @@ int PoweroffDialog::exec(int action)
     adjustSize();
 
     // center window in screen
-    const QRect screen = QApplication::desktop()->screenGeometry();
+    const QRect screen = QGuiApplication::primaryScreen()->geometry();
     move(screen.center() - this->rect().center());
 
     return QDialog::exec();
