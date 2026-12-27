--- third_party/blink/renderer/platform/graphics/canvas_non_2d_resource_provider.cc.orig	2026-12-02 00:03:02 UTC
+++ third_party/blink/renderer/platform/graphics/canvas_non_2d_resource_provider.cc
@@ -91,7 +91,7 @@ CanvasNon2DResourceProvider::Create(
       !shared_image_usage_flags.HasAny(gpu::SHARED_IMAGE_USAGE_WEBGPU_READ |
                                        gpu::SHARED_IMAGE_USAGE_WEBGPU_WRITE);
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // WebGpu preferred canvas on linux is RGBA and interop (vk on gl) is
   // dependent on canvas copies being RGBA (not BGRA).
   should_force_bgra8_to_rgba = true;
