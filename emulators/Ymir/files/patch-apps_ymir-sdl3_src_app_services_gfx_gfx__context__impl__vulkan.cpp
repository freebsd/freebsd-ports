--- apps/ymir-sdl3/src/app/services/gfx/gfx_context_impl_vulkan.cpp.orig	2026-12-13 17:21:22 UTC
+++ apps/ymir-sdl3/src/app/services/gfx/gfx_context_impl_vulkan.cpp
@@ -15,8 +15,8 @@
 #include <SDL3/SDL.h>
 #include <SDL3/SDL_vulkan.h>
 
-#include <backends/imgui_impl_sdl3.h>
-#include <backends/imgui_impl_vulkan.h>
+#include <imgui_impl_sdl3.h>
+#include <imgui_impl_vulkan.h>
 
 #include <cmrc/cmrc.hpp>
 CMRC_DECLARE(ymir_sdl3_shaders);
