Fix build with Qt >= 6.12.0

Forward declaration of  'QFileInfo'

--- src/VBox/Frontends/VirtualBox/src/extradata/UIExtraDataDefs.h.orig	2026-10-19 18:49:39 UTC
+++ src/VBox/Frontends/VirtualBox/src/extradata/UIExtraDataDefs.h
@@ -32,6 +32,7 @@
 #endif
 
 /* Qt includes: */
+#include <QFileInfo>
 #include <QMap>
 #include <QMetaType>
 #include <QObject>
