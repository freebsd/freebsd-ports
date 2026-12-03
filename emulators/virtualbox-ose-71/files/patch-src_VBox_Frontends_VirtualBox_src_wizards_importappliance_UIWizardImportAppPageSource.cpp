Fix build with Qt >= 6.12.0

Undeclared identifier 'QFile'

--- src/VBox/Frontends/VirtualBox/src/wizards/importappliance/UIWizardImportAppPageSource.cpp.orig	2026-04-17 11:20:26 UTC
+++ src/VBox/Frontends/VirtualBox/src/wizards/importappliance/UIWizardImportAppPageSource.cpp
@@ -27,6 +27,7 @@
 
 /* Qt includes: */
 #include <QComboBox>
+#include <QFile>
 #include <QGridLayout>
 #include <QLabel>
 #include <QListWidget>
