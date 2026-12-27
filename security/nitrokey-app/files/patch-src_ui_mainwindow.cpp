--- src/ui/mainwindow.cpp.orig	2020-08-20 12:34:16 UTC
+++ src/ui/mainwindow.cpp
@@ -53,7 +53,7 @@
 
 #include <QFuture>
 #include <QtConcurrent/QtConcurrent>
-#include <QSvgWidget>
+#include <QtSvgWidgets/QSvgWidget>
 
 #include <random>
 
@@ -234,7 +234,7 @@ MainWindow::MainWindow(QWidget *parent):
       new utf8FieldLengthValidator(PWS_SLOTNAME_LENGTH, ui->PWS_EditSlotName));
 
   this->adjustSize();
-  this->move(QApplication::desktop()->screen()->rect().center() - this->rect().center());
+  this->move(QGuiApplication::primaryScreen()->availableGeometry().center() - this->rect().center());
 
   tray.setFile_menu(menuBar());
   ui->progressBar->hide();
@@ -280,7 +280,7 @@ void MainWindow::manageStartPage(){
     make_UI_enabled(true);
 
 
-    QFuture<bool> PWS_unlocked = QtConcurrent::run(libada::i().get(), &libada::isPasswordSafeUnlocked);
+    QFuture<bool> PWS_unlocked = QtConcurrent::run([i = libada::i().get()](){ return i->isPasswordSafeUnlocked();});
     PWS_unlocked.waitForFinished();
     ui->btn_dial_PWS->setEnabled(!PWS_unlocked.result());
     ui->btn_dial_lock->setEnabled(PWS_unlocked.result());
@@ -291,8 +291,8 @@ void MainWindow::manageStartPage(){
 
     if (is_storage){
         QFuture<nitrokey::stick20::DeviceConfigurationResponsePacket::ResponsePayload> status
-                = QtConcurrent::run(nitrokey::NitrokeyManager::instance().get(),
-                                    &nitrokey::NitrokeyManager::get_status_storage);
+                = QtConcurrent::run([nm = nitrokey::NitrokeyManager::instance().get()](){
+                                    return nm->get_status_storage();});
         status.waitForFinished();
 
         bool initialized = !status.result().StickKeysNotInitiated && status.result().SDFillWithRandomChars_u8;
@@ -386,7 +386,7 @@ void MainWindow::initialTimeReset() {
     return;
   }
 
-  QFuture<bool> is_time_synchronized = QtConcurrent::run(libada::i().get(), &libada::is_time_synchronized);
+  QFuture<bool> is_time_synchronized = QtConcurrent::run([i = libada::i().get()](){ return i->is_time_synchronized();});
   is_time_synchronized.waitForFinished();
 
   if (!is_time_synchronized.result()) {
@@ -954,7 +954,7 @@ void MainWindow::on_setToRandomButton_clicked() {
 
 void MainWindow::on_setToRandomButton_clicked() {
   quint64 counter;
-  counter = qrand();
+  counter = QRandomGenerator::global()->generate();
   if (libada::i()->isStorageDeviceConnected()) {
     const int maxDigits = 7;
     counter = counter % ((quint64)pow(10, maxDigits));
@@ -1496,7 +1496,7 @@ void MainWindow::on_PWS_ButtonCreatePW_clicked() {
   //FIXME generate in separate class
   quint32 n;
   const QString PasswordCharSpace = PWS_RANDOM_PASSWORD_CHAR_SPACE;
-  QString generated_password(20, 0);
+  QString generated_password(20, Qt::Initialization::Uninitialized);
 
   for (int i = 0; i < PWS_CreatePWSize; i++) {
     n = get_random();
@@ -1639,7 +1639,7 @@ void MainWindow::on_DeviceConnected() {
 
   ui->statusBar->showMessage(tr("Device connected. Waiting for initialization..."));
 
-  auto result = QtConcurrent::run(libada::i().get(), &libada::get_status_no_except);
+  auto result = QtConcurrent::run([i = libada::i().get()]() {return i->get_status_no_except();});
   result.waitForFinished();
 
   if (result.result() == 2){
