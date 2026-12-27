--- src/services/constants.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/services/constants.cpp
@@ -17,6 +17,7 @@
 
 #include <QDebug>
 #include <QRegExp>
+#include <QRegularExpression>
 #include "constants.h"
 #include "xmllookuptable.h"
 
@@ -107,8 +108,8 @@ QString Constants::getString(const char
 QStringList Constants::getSpaceSeparatedList(const char *key)
 {
     Q_ASSERT(constants_initialized);
-    QString collapsed_string = lookup_constant(key).replace(QRegExp("[\n\t ]"), " ");
-    return collapsed_string.split(" ", QString::SkipEmptyParts);
+    QString collapsed_string = lookup_constant(key).replace(QRegularExpression("[\n\t ]"), " ");
+    return collapsed_string.split(" ", Qt::SkipEmptyParts);
 }
 
 QColor Constants::getColor(const char *key)
