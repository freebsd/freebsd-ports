--- src/Standalone/rotateimage.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/rotateimage.cpp
@@ -1,5 +1,6 @@
 #include "rotateimage.h"
 #include <QGraphicsScene>
+#include <QTransform>
 
 RotateImage::RotateImage(ColorType type)
 {
@@ -10,32 +11,32 @@ void RotateImage::Rotate(std::string image_path, int a
 {
     std::string file_format;
 
-    if (format == kSDIImageFormatJPEG)
+    if (format == (ImageFormat)kSDIImageFormatJPEG)
     {
         file_format = "JPG";
-    }else if (format == ImageFormatColorJpegMonoRaw) //PDF
+    }else if (format == (ImageFormat)ImageFormatColorJpegMonoRaw) //PDF
     {
         if(m_type == ColorTypeMono1){
             file_format = "PBM";
         }else {
             file_format = "JPG";
         }
-    }else if (format == kSDIImageFormatPNM && !multiTiffEnabled)
+    }else if (format == (ImageFormat)kSDIImageFormatPNM && !multiTiffEnabled)
     {
         file_format = "PPM";
-    }else if (format == kSDIImageFormatTIFF)
+    }else if (format == (ImageFormat)kSDIImageFormatTIFF)
     {
         file_format = "TIFF";
-    }else if (format == kSDIImageFormatPNG)
+    }else if (format == (ImageFormat)kSDIImageFormatPNG)
     {
         file_format = "PNG";
-    }else if (format == kSDIImageFormatPNM && multiTiffEnabled) //Multi-TIFF
+    }else if (format == (ImageFormat)kSDIImageFormatPNM && multiTiffEnabled) //Multi-TIFF
     {
         file_format = "PPM";
-    }else if (format == kSDIImageFormatBMP)
+    }else if (format == (ImageFormat)kSDIImageFormatBMP)
     {
         file_format = "BMP";
-    }else if (format == kSDIImageFormatPNM && OFDEnabled)
+    }else if (format == (ImageFormat)kSDIImageFormatPNM && OFDEnabled)
     {
         file_format = "OFD";
     }
@@ -43,10 +44,10 @@ void RotateImage::Rotate(std::string image_path, int a
 
     QImage srcImg(image_path.c_str());
     QPoint center = srcImg.rect().center();
-    QMatrix matrix;
-    matrix.translate(center.x(), center.y());
-    matrix.rotate(angle);
-    QImage dstImg = srcImg.transformed(matrix);
+    QTransform transform;
+    transform.translate(center.x(), center.y());
+    transform.rotate(angle);
+    QImage dstImg = srcImg.transformed(transform);
     //QPixmap dstPix = QPixmap::fromImage(dstImg);
     dstImg.save(QString::fromStdString(image_path), file_format.c_str(), -1);
 }
