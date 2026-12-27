--- src/ui/mainwindow.h.orig	2020-08-20 12:34:16 UTC
+++ src/ui/mainwindow.h
@@ -244,7 +244,7 @@ class utf8FieldLengthValidator : public QValidator { (
 
 
 public:
-  explicit utf8FieldLengthValidator(QObject *parent = 0);
+  explicit utf8FieldLengthValidator(QObject *parent = 0): QValidator(parent){};
   explicit utf8FieldLengthValidator(int _field_max_length, QObject *parent = 0)
       : QValidator(parent), field_max_length(_field_max_length) {}
   virtual State validate(QString &input, int &) const {
