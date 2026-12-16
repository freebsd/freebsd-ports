Fix build with Qt >= 6.12.0
 
Forward declaration of 'QFileInfo'

--- src/VBox/Frontends/VirtualBox/src/runtime/UIBootFailureDialog.cpp.orig	2026-04-17 11:20:14 UTC
+++ src/VBox/Frontends/VirtualBox/src/runtime/UIBootFailureDialog.cpp
@@ -29,6 +29,7 @@
 #include <QApplication>
 #include <QAction>
 #include <QCheckBox>
+#include <QFileInfo>
 #include <QHeaderView>
 #include <QLabel>
 #include <QMenuBar>
