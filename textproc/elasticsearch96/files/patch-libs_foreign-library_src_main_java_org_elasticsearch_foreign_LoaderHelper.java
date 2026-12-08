--- libs/foreign-library/src/main/java/org/elasticsearch/foreign/LoaderHelper.java.orig	2026-12-01 21:11:56 UTC
+++ libs/foreign-library/src/main/java/org/elasticsearch/foreign/LoaderHelper.java
@@ -42,6 +42,8 @@ public class LoaderHelper {
             os = "linux";
         } else if (osname.startsWith("Mac OS")) {
             os = "darwin";
+        } else if (osname.startsWith("FreeBSD")) {
+            os = "freebsd";
         } else {
             os = "unsupported_os[" + osname + "]";
         }
