--- src/cpputils/cpputilsshared/range.h.orig	2026-12-09 19:27:00 UTC
+++ src/cpputils/cpputilsshared/range.h
@@ -35,7 +35,7 @@
 
     typedef typename EClass::ETYPE ETYPE;       
 
-    static const ETYPE INVALID__ = static_cast<ETYPE>(-5000);
+    static const ETYPE INVALID__ = EClass::FIRST__; // never a valid value
     ETYPE value;
 
     EnumRange( ETYPE value_ ) 
