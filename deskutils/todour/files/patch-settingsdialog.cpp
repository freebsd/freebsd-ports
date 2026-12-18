--- settingsdialog.cpp.orig 2026-12-15 20:41:14 UTC
+++ settingsdialog.cpp
@@ -196,7 +196,7 @@
 void SettingsDialog::on_pb_warningColor_clicked()
 {
     QSettings settings;
-    QColor c = QColorDialog::getRgba(settings.value(SETTINGS_DUE_WARNING_COLOR,DEFAULT_DUE_WARNING_COLOR).toInt());
+    QColor c = QColorDialog::getColor(QColor(settings.value(SETTINGS_DUE_WARNING_COLOR,DEFAULT_DUE_WARNING_COLOR).toInt()));
     settings.setValue(SETTINGS_DUE_WARNING_COLOR,c.rgba());
     updateFonts();
 }
@@ -204,7 +204,7 @@
 void SettingsDialog::on_pb_lateColor_clicked()
 {
     QSettings settings;
-    QColor c = QColorDialog::getRgba(settings.value(SETTINGS_DUE_LATE_COLOR,DEFAULT_DUE_LATE_COLOR).toInt());
+    QColor c = QColorDialog::getColor(QColor(settings.value(SETTINGS_DUE_LATE_COLOR,DEFAULT_DUE_LATE_COLOR).toInt()));
     settings.setValue(SETTINGS_DUE_LATE_COLOR,c.rgba());
     updateFonts();
