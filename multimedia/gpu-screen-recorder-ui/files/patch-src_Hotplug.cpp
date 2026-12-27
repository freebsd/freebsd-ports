--- src/Hotplug.cpp.orig	2026-12-11 11:14:15 UTC
+++ src/Hotplug.cpp
@@ -17,6 +17,10 @@ namespace gsr {
         if(started)
             return false;
 
+#ifdef __FreeBSD__
+        // No kernel uevent source on FreeBSD.
+        return false;
+#else
         struct sockaddr_nl nls = {
             AF_NETLINK,
             0,
@@ -39,6 +43,7 @@ namespace gsr {
 
         started = true;
         return true;
+#endif
     }
 
     int Hotplug::steal_fd() {
