Fix build with Qt >= 6.12.0

Undeclared identifier 'QFile'

--- src/VBox/Frontends/VirtualBox/src/VBoxAboutDlg.cpp.orig	2026-04-17 11:19:59 UTC
+++ src/VBox/Frontends/VirtualBox/src/VBoxAboutDlg.cpp
@@ -27,6 +27,7 @@
 
 /* Qt includes: */
 #include <QEvent>
+#include <QFile>
 #include <QLabel>
 #include <QPainter>
 #include <QPushButton>
