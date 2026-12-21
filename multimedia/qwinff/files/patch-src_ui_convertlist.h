--- src/ui/convertlist.h.orig	2026-12-21 10:38:39 UTC
+++ src/ui/convertlist.h
@@ -20,7 +20,7 @@
 
 #include <QWidget>
 #include <QVector>
-#include <QTime>
+#include <QElapsedTimer>
 #include <QHash>
 #include <QMessageBox>
 #include <QModelIndex>
@@ -188,7 +188,7 @@ private:
     void output_filenames_pop(const QString& filename);
     QHash<QString, int>& output_filenames();
 
-    QTime m_startTime;
+    QElapsedTimer m_startTime;
     void init_treewidget(QTreeWidget*);
     void init_treewidget_fill_column_titles(QStringList&);
     void init_treewidget_columns_visibility(QTreeWidget*);
