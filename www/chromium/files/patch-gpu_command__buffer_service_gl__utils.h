--- gpu/command_buffer/service/gl_utils.h.orig	2026-12-22 13:31:19 UTC
+++ gpu/command_buffer/service/gl_utils.h
@@ -97,7 +97,7 @@ void PopulateDRMCapabilities(Capabilities* caps,
                              const FeatureInfo* feature_info);
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 // Returns true if the driver reports that LINEAR dma-bufs of `drm_format` are
 // external-only, or if `drm_format` or LINEAR can't be imported at all.
 // Returns false if they can be sampled as GL_TEXTURE_2D, or if the driver
