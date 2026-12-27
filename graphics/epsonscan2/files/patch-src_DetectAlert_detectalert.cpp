--- src/DetectAlert/detectalert.cpp.orig	2026-11-13 08:55:15 UTC
+++ src/DetectAlert/detectalert.cpp
@@ -1,7 +1,8 @@
 #include "detectalert.h"
 #include "translationstring.h"
 
-#include <QDesktopWidget>
+#include <QApplication>
+#include <QScreen>
 #include <QGridLayout>
 #include <QSpacerItem>
 #include <QDir>
@@ -38,7 +39,7 @@ void DetectAlert::CustomMessageBox(QString dialog_titl
         //IconType icon = Information;
         QMessageBox msgBox(this);
 
-        QDesktopWidget desktop_info;
+        QSize desk = QApplication::primaryScreen()->size();
 
         msgBox.setIconPixmap(QPixmap(":/escan2_app.pngn"));
         msgBox.setText(message);
@@ -52,9 +53,9 @@ void DetectAlert::CustomMessageBox(QString dialog_titl
 
         // 20 is margin
         if(num == 1){
-            msgBox.setGeometry(desktop_info.width() - kMessageBoxWidth - 20, desktop_info.height() - kMessageBoxHeight,  0, 0);
+            msgBox.setGeometry(desk.width() - kMessageBoxWidth - 20, desk.height() - kMessageBoxHeight,  0, 0);
         }else if(num == 2){
-            msgBox.setGeometry(desktop_info.width() - kMessageBoxWidth - 20, desktop_info.height() - kMessageBoxHeight - (kMessageBoxHeight * 1 + (1 * 50)),  0, 0);
+            msgBox.setGeometry(desk.width() - kMessageBoxWidth - 20, desk.height() - kMessageBoxHeight - (kMessageBoxHeight * 1 + (1 * 50)),  0, 0);
         }
 
 
