--- libs/native/src/main/java/org/elasticsearch/nativeaccess/lib/MacCLibrary.java.orig	2026-12-01 21:11:56 UTC
+++ libs/native/src/main/java/org/elasticsearch/nativeaccess/lib/MacCLibrary.java
@@ -21,7 +21,7 @@ import java.lang.foreign.MemorySegment;
  *
  * <p>Both symbols are resolved from the system/default lookup (no dylib to load).
  */
-@LibrarySpecification(unavailableOn = { Platform.LINUX_X64, Platform.LINUX_AARCH64, Platform.WINDOWS_X64 })
+@LibrarySpecification(unavailableOn = { Platform.LINUX_X64, Platform.LINUX_AARCH64, Platform.FREEBSD_X64, Platform.WINDOWS_X64 })
 public interface MacCLibrary {
 
     /**
