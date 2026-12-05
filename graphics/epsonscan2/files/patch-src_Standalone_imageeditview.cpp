--- src/Standalone/imageeditview.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/imageeditview.cpp
@@ -3,6 +3,7 @@
 
 #include <QImageReader>
 #include <QImageIOPlugin>
+#include <QTransform>
 #include <QTimer>
 #include <string>
 #include <cstdio>
@@ -1185,7 +1186,7 @@ void ImageEditView::pdfDialog()
         QImage rotateImages[getItemCount()];
         for(int i=0; i < getItemCount(); i++)
         {
-            rotateImages[i] = m_originalImages[i].transformed(QMatrix().rotate(((QGraphicsPixmapItem*)m_orderItem[i])->rotation()));
+            rotateImages[i] = m_originalImages[i].transformed(QTransform().rotate(((QGraphicsPixmapItem*)m_orderItem[i])->rotation()));
             QSize size = rotateImages[i].size();
             size.scale(rect.size(), Qt::KeepAspectRatio);
             painter.setViewport(rect.x(), rect.y(), size.width(), size.height());
