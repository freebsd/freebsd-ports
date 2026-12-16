--- deps/VectorSimilarity/src/VecSim/info_iterator.h.orig	2026-12-12 16:07:40 UTC
+++ deps/VectorSimilarity/src/VecSim/info_iterator.h
@@ -28,7 +28,7 @@ typedef union {
 typedef union {
     double floatingPointValue; // Floating point value. 64 bits float.
     int64_t integerValue;      // Integer value. Signed 64 bits integer.
-    u_int64_t uintegerValue;   // Unsigned value. Unsigned 64 buts integer.
+    uint64_t uintegerValue;   // Unsigned value. Unsigned 64 buts integer.
     const char *stringValue;   // String value.
 } FieldValue;
 
