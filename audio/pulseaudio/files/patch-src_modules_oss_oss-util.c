Support 24bit audio see Comment 6 of 
https://bugs.freebsd.org/bugzilla/show_bug.cgi?id=198567

Round instead of truncating when converting between the PulseAudio volume
scale and the 0-100 OSS mixer scale, as pa_volume_snprint() does.
https://bugs.freebsd.org/bugzilla/show_bug.cgi?id=301576

--- src/modules/oss/oss-util.c.orig	2022-06-21 10:54:48 UTC
+++ src/modules/oss/oss-util.c
@@ -39,6 +39,22 @@
 
 #include "oss-util.h"
 
+#ifndef DSP_CAP_COPROC
+#define DSP_CAP_COPROC 0x00000800
+#endif
+#ifndef DSP_CAP_TRIGGER
+#define DSP_CAP_TRIGGER 0x00001000
+#endif
+#ifndef DSP_CAP_MMAP
+#define DSP_CAP_MMAP 0x00002000
+#endif
+#ifndef DSP_CAP_MULTI
+#define DSP_CAP_MULTI 0x00004000
+#endif
+#ifndef DSP_CAP_BIND
+#define DSP_CAP_BIND  0x00008000
+#endif
+
 int pa_oss_open(const char *device, int *mode, int* pcaps) {
     static const int nonblock_io = 1;
     int fd = -1;
@@ -269,10 +285,10 @@
 
     pa_cvolume_reset(volume, ss->channels);
 
-    volume->values[0] = PA_CLAMP_VOLUME(((vol & 0xFF) * PA_VOLUME_NORM) / 100);
+    volume->values[0] = (pa_volume_t) PA_CLAMP_VOLUME(((uint64_t) (vol & 0xFF) * PA_VOLUME_NORM + 50) / 100);
 
     if (volume->channels >= 2)
-        volume->values[1] = PA_CLAMP_VOLUME((((vol >> 8) & 0xFF) * PA_VOLUME_NORM) / 100);
+        volume->values[1] = (pa_volume_t) PA_CLAMP_VOLUME(((uint64_t) ((vol >> 8) & 0xFF) * PA_VOLUME_NORM + 50) / 100);
 
     pa_log_debug("Read mixer settings: %s", pa_cvolume_snprint_verbose(cv, sizeof(cv), volume, NULL, false));
     return 0;
@@ -285,11 +301,11 @@
 
     l = volume->values[0] > PA_VOLUME_NORM ? PA_VOLUME_NORM : volume->values[0];
 
-    vol = (l*100)/PA_VOLUME_NORM;
+    vol = (unsigned) (((uint64_t) l * 100 + (uint64_t) PA_VOLUME_NORM / 2) / (uint64_t) PA_VOLUME_NORM);
 
     if (ss->channels >= 2) {
         r = volume->values[1] > PA_VOLUME_NORM ? PA_VOLUME_NORM : volume->values[1];
-        vol |= ((r*100)/PA_VOLUME_NORM) << 8;
+        vol |= (unsigned) (((uint64_t) r * 100 + (uint64_t) PA_VOLUME_NORM / 2) / (uint64_t) PA_VOLUME_NORM) << 8;
     }
 
     if (ioctl(fd, mixer, &vol) < 0)
