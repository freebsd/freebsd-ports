--- gpu/command_buffer/service/gl_utils.cc.orig	2026-12-22 13:31:19 UTC
+++ gpu/command_buffer/service/gl_utils.cc
@@ -31,7 +31,7 @@
 #include "ui/ozone/public/surface_factory_ozone.h"
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "third_party/libdrm/src/include/drm/drm_fourcc.h"
 #include "ui/gl/gl_display.h"
 #include "ui/gl/gl_surface_egl.h"
@@ -389,7 +389,7 @@ void PopulateDRMCapabilities(Capabilities* caps,
 }
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 bool LinearDmaBufRequiresExternalSampler(uint32_t drm_format) {
   gl::GLDisplayEGL* display = gl::GLSurfaceEGL::GetGLDisplayEGL();
   if (!display || !display->IsInitialized() ||
