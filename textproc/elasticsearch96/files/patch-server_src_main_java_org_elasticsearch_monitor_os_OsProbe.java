--- server/src/main/java/org/elasticsearch/monitor/os/OsProbe.java.orig	2026-12-01 21:11:56 UTC
+++ server/src/main/java/org/elasticsearch/monitor/os/OsProbe.java
@@ -291,7 +291,7 @@ public class OsProbe {
                 return null;
             }
         } else {
-            assert Constants.MAC_OS_X;
+            assert Constants.MAC_OS_X || Constants.FREE_BSD;
             if (getSystemLoadAverage == null) {
                 return null;
             }
