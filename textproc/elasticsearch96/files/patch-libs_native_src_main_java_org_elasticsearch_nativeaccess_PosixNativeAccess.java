--- libs/native/src/main/java/org/elasticsearch/nativeaccess/PosixNativeAccess.java.orig	2026-12-01 21:11:56 UTC
+++ libs/native/src/main/java/org/elasticsearch/nativeaccess/PosixNativeAccess.java
@@ -136,7 +136,15 @@ public abstract class PosixNativeAccess extends Abstra
         if (libc.close(fd) != 0) {
             logger.warn("Failed to close file [" + path + "] after getting stats: " + libc.strerror(libc.errno()));
         }
-        return OptionalLong.of(stats.st_blocks() * 512);
+
+        long bytesUsed = stats.st_blocks() * 512;
+
+        // On FreeBSD, st_blocks returns the actual blocks used
+        if (System.getProperty("os.name").startsWith("FreeBSD")) {
+            bytesUsed = stats.st_size();
+        }
+
+        return OptionalLong.of(bytesUsed);
     }
 
     @SuppressForbidden(reason = "Using mkdirs")
