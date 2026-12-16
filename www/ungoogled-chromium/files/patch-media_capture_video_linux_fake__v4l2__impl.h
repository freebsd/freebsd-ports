--- media/capture/video/linux/fake_v4l2_impl.h.orig	2026-12-02 00:03:02 UTC
+++ media/capture/video/linux/fake_v4l2_impl.h
@@ -5,7 +5,13 @@
 #ifndef MEDIA_CAPTURE_VIDEO_LINUX_FAKE_V4L2_IMPL_H_
 #define MEDIA_CAPTURE_VIDEO_LINUX_FAKE_V4L2_IMPL_H_
 
+#include "build/build_config.h"
+#if BUILDFLAG(IS_OPENBSD)
+#include <sys/videoio.h>
+typedef __uint32_t __u32;
+#else
 #include <linux/videodev2.h>
+#endif
 
 #include <map>
 #include <optional>
@@ -53,7 +59,7 @@ class CAPTURE_EXPORT FakeV4L2Impl : public V4L2Capture
   // Implementation of V4L2CaptureDevice interface:
   int open(const char* device_name, int flags) override;
   int close(int fd) override;
-  int ioctl(int fd, int request, void* argp) override;
+  int ioctl(int fd, unsigned long request, void* argp) override;
   void* mmap(void* start,
              size_t length,
              int prot,
