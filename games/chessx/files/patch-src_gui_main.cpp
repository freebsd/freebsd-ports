--- src/gui/main.cpp.orig	2026-03-12 11:06:11 UTC
+++ src/gui/main.cpp
@@ -112,13 +112,7 @@
 
     QDir dir(QApplication::applicationDirPath());
 
-#ifdef QT_DEBUG
     QApplication::addLibraryPath(dir.absolutePath());
-#else
-    QStringList l;
-    l<<dir.absolutePath();
-    QApplication::setLibraryPaths(l);
-#endif
 
 #ifdef Q_OS_WIN
     dir.cd("platforms");
