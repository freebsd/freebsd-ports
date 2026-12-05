--- src/Standalone/previewwindow.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/previewwindow.cpp
@@ -72,7 +72,7 @@ void PreviewWindow::initialize(MainWindow* window)
         m_WidthSizeLabel->setGeometry(m_SizeFrame->width()/2.2 + m_SizeFrame->width()/20 + m_WidthIconImageLabel->width()-10, 10, 80, WidthIconImage.height());
 
         QPalette pal = m_WidthSizeLabel->palette();
-        pal.setColor(QPalette::Foreground, QColor("#ffffff"));
+        pal.setColor(QPalette::WindowText, QColor("#ffffff"));
         m_WidthSizeLabel->setPalette(pal);
         m_WidthSizeLabel->show();
 
