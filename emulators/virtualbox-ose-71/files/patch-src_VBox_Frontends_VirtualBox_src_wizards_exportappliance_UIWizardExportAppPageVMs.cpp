Fix build with Qt >= 6.12.0
 
Forward declaration of 'QFileInfo'

--- src/VBox/Frontends/VirtualBox/src/wizards/exportappliance/UIWizardExportAppPageVMs.cpp.orig	2026-04-17 11:20:25 UTC
+++ src/VBox/Frontends/VirtualBox/src/wizards/exportappliance/UIWizardExportAppPageVMs.cpp
@@ -27,6 +27,7 @@
 
 /* Qt includes: */
 #include <QApplication>
+#include <QFileInfo>
 #include <QVBoxLayout>
 
 /* GUI includes: */
