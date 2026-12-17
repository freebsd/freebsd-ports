--- depends/mglpp/depends/mgl/src/window/x11.c.orig	2026-12-09 06:02:43 UTC
+++ depends/mglpp/depends/mgl/src/window/x11.c
@@ -11,6 +11,9 @@
 #ifdef __GNU__
 #define PATH_MAX 4096
 #define HOST_NAME_MAX 256
+#elif defined(__FreeBSD__)
+#include <limits.h>
+#define HOST_NAME_MAX _POSIX_HOST_NAME_MAX
 #endif
 
 #include <stdlib.h>
