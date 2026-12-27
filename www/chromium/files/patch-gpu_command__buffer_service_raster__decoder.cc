--- gpu/command_buffer/service/raster_decoder.cc.orig	2026-12-22 13:31:19 UTC
+++ gpu/command_buffer/service/raster_decoder.cc
@@ -120,7 +120,7 @@
 #include "ui/gfx/linux/drm_util_linux.h"  // nogncheck
 #endif                                    // BUILDFLAG(IS_CHROMEOS)
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "third_party/libdrm/src/include/drm/drm_fourcc.h"
 #endif
 
@@ -1155,7 +1155,7 @@ Capabilities RasterDecoderImpl::GetCapabilities() {
       feature_info()->feature_flags().oes_compressed_etc1_rgb8_texture;
   caps.image_ar30 = feature_info()->feature_flags().chromium_image_ar30;
   caps.image_ab30 = feature_info()->feature_flags().chromium_image_ab30;
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // XB30 video frames are CPU-written LINEAR dma-bufs sampled as
   // GL_TEXTURE_2D. Media falls back to YV12 if the driver can't do that.
   if (caps.image_ab30 &&
