-- Adapt SingleApplication to Qt 6.6 QSharedMemory API.
-- Qt 6.6 changed QSharedMemory to use QNativeIpcKey.  The legacy key
-- constructor is now available via QSharedMemory::legacyNativeKey().
--- lib/singleapplication/singleapplication.cpp.orig	2026-12-09 10:44:23 UTC
+++ lib/singleapplication/singleapplication.cpp
@@ -68,7 +68,7 @@ SingleApplication::SingleApplication( int &argc, char 
     // By explicitly attaching it and then deleting it we make sure that the
     // memory is deleted even after the process has crashed on Unix.
 #if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
-    d->memory = new QSharedMemory( QNativeIpcKey( d->blockServerName ) );
+    d->memory = new QSharedMemory( QSharedMemory::legacyNativeKey( d->blockServerName ) );
 #else
     d->memory = new QSharedMemory( d->blockServerName );
 #endif
@@ -77,7 +77,7 @@ SingleApplication::SingleApplication( int &argc, char 
 #endif
     // Guarantee thread safe behaviour with a shared memory block.
 #if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
-    d->memory = new QSharedMemory( QNativeIpcKey( d->blockServerName ) );
+    d->memory = new QSharedMemory( QSharedMemory::legacyNativeKey( d->blockServerName ) );
 #else
     d->memory = new QSharedMemory( d->blockServerName );
 #endif
