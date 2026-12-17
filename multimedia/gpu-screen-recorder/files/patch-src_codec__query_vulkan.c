--- src/codec_query/vulkan.c.orig	2026-12-11 11:14:43 UTC
+++ src/codec_query/vulkan.c
@@ -5,6 +5,9 @@
 #include <stdio.h>
 #include <string.h>
 #include <stdlib.h>
+// stat() for comparing render nodes by device number. FreeBSD defines
+// major()/minor() in <sys/types.h>, which xf86drm.h already includes.
+#include <sys/stat.h>
 #include <xf86drm.h>
 #include <dlfcn.h>
 #define VK_NO_PROTOTYPES
@@ -350,7 +353,13 @@ bool gsr_get_supported_video_codecs_vulkan(gsr_support
             continue;
 
         snprintf(device_card_path, sizeof(device_card_path), DRM_RENDER_DEV_NAME, DRM_DIR_NAME, (int)device_drm_properties.renderMinor);
-        if(strcmp(device_card_path, render_path) == 0) {
+        // LinuxKPI's DRM major/minor numbers do not match the /dev/dri node
+        // name suffixes, so compare real device numbers as a fallback.
+        struct stat card_render_stat;
+        if(strcmp(device_card_path, render_path) == 0 ||
+           (stat(render_path, &card_render_stat) == 0 &&
+            (int64_t)major(card_render_stat.st_rdev) == device_drm_properties.renderMajor &&
+            (int64_t)minor(card_render_stat.st_rdev) == device_drm_properties.renderMinor)) {
             physical_device = physical_devices[i];
             *device_index_ret = i;
             break;
