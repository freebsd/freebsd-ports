--- platforms/unix/plugins/CameraPlugin/sqCamera-linux.c.orig	2026-06-27 09:13:44 UTC
+++ platforms/unix/plugins/CameraPlugin/sqCamera-linux.c
@@ -51,7 +51,9 @@
 #include <sys/ioctl.h>
 #include <dlfcn.h>
 
+#if defined(__linux__)
 #include <asm/types.h>	  /* for videodev2.h */
+#endif
 
 /* See for example
  * https://www.kernel.org/doc/html/v5.4/media/uapi/v4l/video.html
