--- src/ui/previewdialog.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/ui/previewdialog.cpp
@@ -29,7 +29,7 @@ QString sec2hms(int seconds)
     int m = (seconds % 3600) / 60;
     int s = (seconds % 60);
     QString result;
-    result.sprintf("%02d:%02d:%02d", h, m, s);
+    result = QString::asprintf("%02d:%02d:%02d", h, m, s);
     return result;
 }
 }
