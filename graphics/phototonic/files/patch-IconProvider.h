Fix build with Qt >= 6.12.0

Forward declaration of 'QHash'

--- IconProvider.h.orig	2026-10-30 14:59:57 UTC
+++ IconProvider.h
@@ -4,6 +4,7 @@
 
 #pragma once
 #include <QFileIconProvider>
+#include <QHash>
 #include <QMimeDatabase>
 
 class IconProvider : public QFileIconProvider
@@ -24,4 +25,4 @@ class IconProvider : public QFileIconProvider (private
     QMimeDatabase m_mimeDb;
 };
 
-#endif // ICONPROVIDER_H
\ No newline at end of file
+#endif // ICONPROVIDER_H
