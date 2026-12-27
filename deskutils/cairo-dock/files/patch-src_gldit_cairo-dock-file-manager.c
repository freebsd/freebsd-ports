--- src/gldit/cairo-dock-file-manager.c.orig	2026-12-06 12:40:01 UTC
+++ src/gldit/cairo-dock-file-manager.c
@@ -23,7 +23,11 @@
 #include <sys/stat.h>    // stat, mkdir
 #include <fcntl.h>  // open
 #include <unistd.h> // unlink
+#ifdef __FreeBSD__
+#include <sys/socket.h>  // sendfile
+#else
 #include <sys/sendfile.h>  // sendfile
+#endif
 #include <errno.h>  // errno
 
 #include "gldi-config.h"
