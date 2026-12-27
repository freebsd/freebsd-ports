--- src/libada.cpp.orig	2020-08-20 12:34:16 UTC
+++ src/libada.cpp
@@ -319,7 +319,7 @@ bool libada::is_time_synchronized() {
 
 #include <QDateTime>
 bool libada::is_time_synchronized() {
-  auto time = QDateTime::currentDateTimeUtc().toTime_t();
+  auto time = QDateTime::currentSecsSinceEpoch();
   try{
     nm::instance()->set_time_soft(time);
     return true;
@@ -336,7 +336,7 @@ bool libada::set_current_time() {
 }
 
 bool libada::set_current_time() {
-  auto time = QDateTime::currentDateTimeUtc().toTime_t();
+  auto time = QDateTime::currentSecsSinceEpoch();
   nm::instance()->set_time(time);
   return true;
 }
