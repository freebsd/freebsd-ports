--- libs/simdjson/src/main/java/org/elasticsearch/simdjson/internal/SimdJsonLibrary.java.orig	2026-12-01 21:11:56 UTC
+++ libs/simdjson/src/main/java/org/elasticsearch/simdjson/internal/SimdJsonLibrary.java
@@ -32,7 +32,7 @@ import java.lang.foreign.MemorySegment;
  * the Java array for the duration of the call. This eliminates the memcpy
  * that the non-critical variants require.
  */
-@LibrarySpecification(name = "simdjson", unavailableOn = { Platform.DARWIN_X64 })
+@LibrarySpecification(name = "simdjson-es", unavailableOn = { Platform.DARWIN_X64 })
 public interface SimdJsonLibrary {
 
     /**
