--- todotablemodel.cpp.orig	2023-04-16 10:22:34.000000000 +0300
+++ todotablemodel.cpp	2026-12-17 17:53:31.571248000 +0300
@@ -140,7 +140,7 @@
 
     }
 
-  return QVariant::Invalid;
+  return QVariant();
 }
 
 bool TodoTableModel::setData(const QModelIndex & index, const QVariant & value, int role)
