--- src/services/paths.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/services/paths.cpp
@@ -20,6 +20,8 @@
 #include <QDebug>
 #include <QLibraryInfo>
 
+#define DATA_PATH "%%DATADIR%%"
+
 namespace {
     QString app_path;
 }
