--- vita3k/renderer/src/vulkan/renderer.cpp.orig	2026-11-24 15:09:49 UTC
+++ vita3k/renderer/src/vulkan/renderer.cpp
@@ -225,7 +225,7 @@ static bool detect_patch_bcn(bool *support_dxt) {
 }
 #endif
 
-#if defined(__linux__) && !defined(__ANDROID__)
+#if (defined(__linux__) || defined(__FreeBSD__)) && !defined(__ANDROID__)
 static bool has_instance_extension(const std::vector<vk::ExtensionProperties> &available_extensions, const std::string_view target_name) {
     return std::ranges::find_if(available_extensions, [&](const vk::ExtensionProperties &ext) {
         return std::string_view(ext.extensionName.data()) == target_name;
