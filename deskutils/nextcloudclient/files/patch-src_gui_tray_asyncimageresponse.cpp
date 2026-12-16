Fix build with Qt >= 6.12.0

Forward declaration of 'QFileInfo'.

--- src/gui/tray/asyncimageresponse.cpp.orig	2026-11-04 10:09:21 UTC
+++ src/gui/tray/asyncimageresponse.cpp
@@ -6,6 +6,7 @@
 #include "asyncimageresponse.h"
 #include "trayimageutils.h"
 
+#include <QFileInfo>
 #include <QIcon>
 #include <QMimeDatabase>
 #include <QPainter>
