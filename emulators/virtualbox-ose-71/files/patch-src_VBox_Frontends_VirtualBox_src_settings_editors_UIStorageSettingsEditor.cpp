Fix build with Qt >= 6.12.0
 
Forward declaration of 'QFileInfo'

--- src/VBox/Frontends/VirtualBox/src/settings/editors/UIStorageSettingsEditor.cpp.orig	2026-04-17 11:20:19 UTC
+++ src/VBox/Frontends/VirtualBox/src/settings/editors/UIStorageSettingsEditor.cpp
@@ -34,6 +34,7 @@
 #include <QCommonStyle>
 #include <QDrag>
 #include <QDragMoveEvent>
+#include <QFileInfo>
 #include <QGridLayout>
 #include <QItemDelegate>
 #include <QLabel>
