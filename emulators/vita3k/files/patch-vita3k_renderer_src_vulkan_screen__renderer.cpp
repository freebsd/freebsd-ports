--- vita3k/renderer/src/vulkan/screen_renderer.cpp.orig	2026-11-24 15:09:49 UTC
+++ vita3k/renderer/src/vulkan/screen_renderer.cpp
@@ -29,7 +29,7 @@
 #elif defined(__APPLE__)
 #include <vkutil/native_surface.h>
 #include <vulkan/vulkan_metal.h>
-#elif defined(__linux__) && !defined(__ANDROID__)
+#elif (defined(__linux__) || defined(__FreeBSD__)) && !defined(__ANDROID__)
 #if defined(HAVE_X11)
 #include <vulkan/vulkan_xlib.h>
 #if defined(VK_USE_PLATFORM_XCB_KHR)
