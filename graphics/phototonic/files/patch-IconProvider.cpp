Fix build with Qt >= 6.12.0

Forward declaration of 'QFileInfo'

--- IconProvider.cpp.orig	2026-10-30 14:59:57 UTC
+++ IconProvider.cpp
@@ -1,5 +1,7 @@
 #include "IconProvider.h"
 
+#include <QFileInfo>
+
 QIcon IconProvider::icon(const QFileInfo &info) const
 {
     if (info.filePath().endsWith('/') || info.isDir()) {
