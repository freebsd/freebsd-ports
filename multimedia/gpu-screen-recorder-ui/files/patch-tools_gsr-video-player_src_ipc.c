--- tools/gsr-video-player/src/ipc.c.orig	2026-12-22 20:24:14 UTC
+++ tools/gsr-video-player/src/ipc.c
@@ -1,5 +1,6 @@
 #include "ipc.h"
 
+#include <sys/types.h>
 #include <sys/socket.h>
 
 #include <errno.h>
