-- Disable upstream's exceptions_off / rtti_off CONFIG flags.
-- Qt6's signal/slot templates call QtPrivate::assertObjectType<T>(), which
-- falls back to dynamic_cast when Qt itself was built with RTTI.  Application
-- QObject subclasses compiled without RTTI lack typeinfo, so connecting a
-- base-class signal (e.g. QStackedWidget::currentChanged) from a subclass
-- instance segfaults in __dynamic_cast() on FreeBSD.
-- see https://github.com/flaviotordini/minitube/issues/267
--
-- Also keep SingleApplication disabled on non-mac because it requires extra
-- porting for Qt 6.6 QSharedMemory API changes.

--- minitube.pro.orig	2024-08-09 22:52:50 UTC
+++ minitube.pro
@@ -1,4 +1,4 @@
-CONFIG += c++17 exceptions_off rtti_off object_parallel_to_source
+CONFIG += c++17 object_parallel_to_source
 
 TEMPLATE = app
 VERSION = 4.0
@@ -46,8 +46,8 @@ include(lib/media/media.pri)
 include(lib/media/media.pri)
 
 !mac {
-    DEFINES += QAPPLICATION_CLASS=QApplication
-    include(lib/singleapplication/singleapplication.pri)
+    #DEFINES += QAPPLICATION_CLASS=QApplication
+    #include(lib/singleapplication/singleapplication.pri)
 }
 
 INCLUDEPATH += $$PWD/src
