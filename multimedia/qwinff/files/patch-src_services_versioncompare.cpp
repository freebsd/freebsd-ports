--- src/services/versioncompare.cpp.orig	2026-12-21 10:38:39 UTC
+++ src/services/versioncompare.cpp
@@ -108,7 +108,7 @@ bool Version::operator >=(const Version&
 VersionRange::VersionRange(const QString &s)
 {
     if (!s.isEmpty()) {
-        QStringList lst = s.split(",", QString::SkipEmptyParts);
+        QStringList lst = s.split(",", Qt::SkipEmptyParts);
         foreach (QString range, lst) {
             m_range.push_back(range.trimmed());
         }
