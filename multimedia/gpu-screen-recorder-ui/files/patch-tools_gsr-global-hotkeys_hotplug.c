--- tools/gsr-global-hotkeys/hotplug.c.orig	2026-12-11 11:14:15 UTC
+++ tools/gsr-global-hotkeys/hotplug.c
@@ -15,6 +15,10 @@
 bool hotplug_event_init(hotplug_event *self) {
     memset(self, 0, sizeof(*self));
 
+#ifdef __FreeBSD__
+    // No kernel uevent source on FreeBSD.
+    return false;
+#else
     struct sockaddr_nl nls = {
         .nl_family = AF_NETLINK,
         .nl_pid = 0,
@@ -35,6 +39,7 @@ bool hotplug_event_init(hotplug_event *s
 
     self->fd = fd;
     return true;
+#endif
 }
 
 void hotplug_event_deinit(hotplug_event *self) {
