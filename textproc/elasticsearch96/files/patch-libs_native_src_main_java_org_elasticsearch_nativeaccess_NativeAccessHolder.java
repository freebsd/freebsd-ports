--- libs/native/src/main/java/org/elasticsearch/nativeaccess/NativeAccessHolder.java.orig	2026-12-01 21:11:56 UTC
+++ libs/native/src/main/java/org/elasticsearch/nativeaccess/NativeAccessHolder.java
@@ -29,6 +29,8 @@ class NativeAccessHolder {
                 inst = new MacNativeAccess();
             } else if (os.startsWith("Windows")) {
                 inst = new WindowsNativeAccess();
+            } else if (os.startsWith("FreeBSD")) {
+                inst = new FreebsdNativeAccess();
             } else {
                 logger.warn("Unsupported OS [" + os + "]. Native methods will be disabled.");
             }
