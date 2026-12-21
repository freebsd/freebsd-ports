--- src/qmpwidget/qmpwidget.h.orig	2026-12-21 10:38:39 UTC
+++ src/qmpwidget/qmpwidget.h
@@ -29,7 +29,7 @@
 class QAbstractSlider;
 class QImage;
 class QProcess;
-class QStringList;
+#include <QStringList>
 
 class QMPProcess;
 
