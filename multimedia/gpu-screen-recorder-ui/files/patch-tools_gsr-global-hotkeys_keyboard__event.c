--- tools/gsr-global-hotkeys/keyboard_event.c.orig	2026-12-22 20:24:14 UTC
+++ tools/gsr-global-hotkeys/keyboard_event.c
@@ -15,6 +15,7 @@
 #include <unistd.h>
 #include <dirent.h>
 #include <poll.h>
+#include <sys/ioctl.h>
 
 /* LINUX */
 #include <linux/input.h>
