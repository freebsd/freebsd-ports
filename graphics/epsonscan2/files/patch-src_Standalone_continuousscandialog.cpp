--- src/Standalone/continuousscandialog.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/continuousscandialog.cpp
@@ -34,7 +34,7 @@ void ContinuousScanDialog::Initialize(QString message,
 
     //文字色を変更
     QPalette pal = ui->noimage_label->palette();
-    pal.setColor(QPalette::Foreground, QColor("#FFFFFF"));
+    pal.setColor(QPalette::WindowText, QColor("#FFFFFF"));
     ui->noimage_label->setPalette(pal);
 
     this->ChangeStrings(dialog_type, message);
