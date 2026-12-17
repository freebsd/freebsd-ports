--- src/capture/v4l2.c.orig	2026-12-11 11:14:43 UTC
+++ src/capture/v4l2.c
@@ -11,7 +11,11 @@
 #include <sys/ioctl.h>
 #include <sys/mman.h>
 #include <linux/videodev2.h>
+// linux/dma-buf.h does not exist on FreeBSD and multimedia/v4l_compat does
+// not provide it. Its symbols are only referenced in commented-out code.
+#ifndef __FreeBSD__
 #include <linux/dma-buf.h>
+#endif
 #include <drm_fourcc.h>
 
 #include <stdlib.h>
