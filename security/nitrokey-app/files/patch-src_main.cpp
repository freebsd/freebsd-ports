--- src/main.cpp.orig	2020-08-20 12:34:16 UTC
+++ src/main.cpp
@@ -46,8 +46,6 @@ void configureTranslator(const QApplication &a, const 
 void configureTranslator(const QApplication &a, const QCommandLineParser &parser, const QString &settings_language,
                          QTranslator &myappTranslator);
 
-void configureRandomGenerator();
-
 int main(int argc, char *argv[]) {
   qRegisterMetaType<QMap<QString, QVariant>>();
   issue_43_workaround();
@@ -112,7 +110,6 @@ int main(int argc, char *argv[]) {
      QTimer::singleShot(3000,splash,SLOT(deleteLater())); */
 
 
-  configureRandomGenerator();
   a.setQuitOnLastWindowClosed(false);
 
 
@@ -173,11 +170,6 @@ int main(int argc, char *argv[]) {
 #endif
   return retcode;
 }
-
-void configureRandomGenerator() {
-    QDateTime local(QDateTime::currentDateTime());
-    qsrand(static_cast<uint> (local.currentMSecsSinceEpoch() % 2000000000));
-  }
 
 void configureTranslator(const QApplication &a, const QCommandLineParser &parser, const QString &settings_language,
                          QTranslator &myappTranslator) {
