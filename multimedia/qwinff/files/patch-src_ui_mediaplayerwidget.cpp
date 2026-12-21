--- src/ui/mediaplayerwidget.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/ui/mediaplayerwidget.cpp
@@ -36,7 +36,7 @@ QString sec2hms(int seconds)
     int m = (seconds % 3600) / 60;
     int s = (seconds % 60);
     QString result;
-    result.sprintf("%02d:%02d:%02d", h, m, s);
+    result = QString::asprintf("%02d:%02d:%02d", h, m, s);
     return result;
 }
 }
@@ -178,8 +178,8 @@ void MediaPlayerWidget::togglePlayPause(
 
 void MediaPlayerWidget::wheelEvent(QWheelEvent *event)
 {
-    int numDegrees = event->delta() / 8; // delta is in eighths of a degree
-    if (event->orientation() == Qt::Vertical) {
+    int numDegrees = event->angleDelta().y() / 8; // delta is in eighths of a degree
+    if (event->angleDelta().y() != 0) {
         if (numDegrees >= 0) {
             seekForward();
         } else {
