--- tools/gsr-global-hotkeys/twin_keyboard.c.orig	2026-12-22 20:24:14 UTC
+++ tools/gsr-global-hotkeys/twin_keyboard.c
@@ -12,7 +12,7 @@
 #include <unistd.h>
 #include <dirent.h>
 #include <sys/stat.h>
-#include <sys/sysmacros.h>
+#include <sys/ioctl.h>
 
 /* LINUX */
 #include <linux/uinput.h>
