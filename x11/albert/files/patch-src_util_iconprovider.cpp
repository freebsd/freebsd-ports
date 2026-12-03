Fix build with Qt >= 6.12.0

Forward declaration of 'QFileInfo'

--- src/util/iconprovider.cpp.orig	2025-07-12 09:31:21 UTC
+++ src/util/iconprovider.cpp
@@ -4,6 +4,7 @@
 #include "logging.h"
 #include <QApplication>
 #include <QFileIconProvider>
+#include <QFileInfo>
 #include <QIconEngine>
 #include <QMetaEnum>
 #include <QPainter>
