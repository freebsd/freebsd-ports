--- mainwindow.cpp.orig 2026-12-15 20:41:14 UTC
+++ mainwindow.cpp
@@ -18,10 +18,10 @@
 #include <QShortcut>
 #include <QCloseEvent>
 #include <QtAwesome.h>
-#include <QDesktopWidget>
 #include <QDir>
 #include <QSystemTrayIcon>
 #include <QDesktopServices>
+#include <QRegularExpression>
 #include <QUuid>

 QNetworkAccessManager *networkaccessmanager;
@@ -286,10 +286,11 @@
             word = word.remove(0,1);
         }
         if(word.length()==0) break;
-        regexpstring += start+QRegExp::escape(word)+".*$)";
+        regexpstring += start+QRegularExpression::escape(word)+".*$)";
     }
-    QRegExp regexp(regexpstring,Qt::CaseInsensitive);
-    proxyModel->setFilterRegExp(regexp);
+    QRegularExpression regexp(regexpstring);
+    regexp.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
+    proxyModel->setFilterRegularExpression(regexp);
     //qDebug()<<"Setting filter: "<<regexp.pattern();
     proxyModel->setFilterKeyColumn(1);
     updateTitle();
@@ -444,7 +445,7 @@

     if(ui->context_lock->isChecked()){
         // The line should have the context of the search field except any negative search
-        QStringList contexts = ui->lineEdit_2->text().split(QRegExp("\\s"));
+        QStringList contexts = ui->lineEdit_2->text().split(QRegularExpression("\\s"));
         for(QString context:contexts){
          if(context.length()>0 && context.at(0)=='!') continue; // ignore this one
          if(!s.contains(context,Qt::CaseInsensitive)){
