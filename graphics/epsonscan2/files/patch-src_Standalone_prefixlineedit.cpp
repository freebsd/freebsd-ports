--- src/Standalone/prefixlineedit.cpp.orig	2026-11-13 08:55:16 UTC
+++ src/Standalone/prefixlineedit.cpp
@@ -1,4 +1,5 @@
 #include "mainwindow.h"
+#include <QRegularExpression>
 
 PrefixLineedit::PrefixLineedit(QWidget *parent) :
     QLineEdit(parent),
@@ -17,8 +18,8 @@ QString PrefixLineedit::set_prefix(QString prefix){
 QString PrefixLineedit::set_prefix(QString prefix){
 
     //入力制限文字チェック
-    QRegExp r1("^.*[/:.*?\"<>|].*");
-    if(r1.exactMatch(prefix) || prefix.indexOf("\\") != -1){
+    QRegularExpression r1("^.*[/:.*?\"<>|].*");
+    if(r1.match(prefix).hasMatch() || prefix.indexOf("\\") != -1){
         BanMessageBox();
         current_prefix = DEFAULT_PREFIX;
         this->setText(DEFAULT_PREFIX);
