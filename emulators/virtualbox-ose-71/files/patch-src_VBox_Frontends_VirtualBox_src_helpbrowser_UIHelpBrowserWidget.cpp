Fix build with Qt >= 6.12.0
 
Undeclared identifier 'QFile'

--- src/VBox/Frontends/VirtualBox/src/helpbrowser/UIHelpBrowserWidget.cpp.orig	2026-04-17 11:20:06 UTC
+++ src/VBox/Frontends/VirtualBox/src/helpbrowser/UIHelpBrowserWidget.cpp
@@ -37,6 +37,7 @@
 #include <QtHelp/QHelpSearchQueryWidget>
 #include <QtHelp/QHelpSearchResultWidget>
 
+#include <QFile>
 #include <QLabel>
 #include <QListWidget>
 #include <QMenu>
