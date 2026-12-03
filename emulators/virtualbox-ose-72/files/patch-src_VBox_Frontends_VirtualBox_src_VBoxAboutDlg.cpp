Fix build with Qt >= 6.12.0

Undeclared identifier 'QFile'

--- src/VBox/Frontends/VirtualBox/src/VBoxAboutDlg.cpp.orig	2026-10-19 18:49:36 UTC
+++ src/VBox/Frontends/VirtualBox/src/VBoxAboutDlg.cpp
@@ -28,6 +28,7 @@
 /* Qt includes: */
 #include <QGuiApplication>
 #include <QEvent>
+#include <QFile>
 #include <QLabel>
 #include <QPainter>
 #include <QPushButton>
