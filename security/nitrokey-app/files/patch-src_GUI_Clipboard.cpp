--- src/GUI/Clipboard.cpp.orig	2020-08-20 12:34:16 UTC
+++ src/GUI/Clipboard.cpp
@@ -37,7 +37,7 @@ void Clipboard::copyToClipboard(QString text, int time
 
 void Clipboard::copyToClipboard(QString text, int time) {
   if (text.length() != 0) {
-    lastClipboardTime = QDateTime::currentDateTime().toTime_t() + time - 1;
+    lastClipboardTime = QDateTime::currentSecsSinceEpoch() + time - 1;
     clipboard->setText(text);
     secretInClipboard = text;
   }
@@ -46,7 +46,7 @@ void Clipboard::checkClipboard_Valid(bool force_clear)
 
 #include <core/SecureString.h>
 void Clipboard::checkClipboard_Valid(bool force_clear) {
-  uint64_t currentTime = QDateTime::currentDateTime().toTime_t();
+  uint64_t currentTime = QDateTime::currentSecsSinceEpoch();
 
   if (force_clear || (currentTime >= lastClipboardTime)) {
     if (clipboard->text() == secretInClipboard) {
