Fix build with Qt >= 6.12.0
 
Forward declaration of 'QFileInfo'

--- src/VBox/Frontends/VirtualBox/src/helpbrowser/UIHelpViewer.cpp.orig	2026-04-17 11:20:06 UTC
+++ src/VBox/Frontends/VirtualBox/src/helpbrowser/UIHelpViewer.cpp
@@ -28,6 +28,7 @@
 /* Qt includes: */
 #include <QApplication>
 #include <QClipboard>
+#include <QFileInfo>
 #include <QtGlobal>
 #include <QtHelp/QHelpEngine>
 #include <QtHelp/QHelpContentWidget>
