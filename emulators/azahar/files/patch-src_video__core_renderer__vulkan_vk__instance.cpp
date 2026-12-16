--- src/video_core/renderer_vulkan/vk_instance.cpp.orig	2026-11-29 18:50:54 UTC
+++ src/video_core/renderer_vulkan/vk_instance.cpp
@@ -396,7 +396,10 @@ bool Instance::CreateDevice() {
 
 bool Instance::CreateDevice() {
     const vk::StructureChain feature_chain = physical_device.getFeatures2<
-        vk::PhysicalDeviceFeatures2, vk::PhysicalDevicePortabilitySubsetFeaturesKHR,
+        vk::PhysicalDeviceFeatures2,
+#ifdef VK_KHR_portability_subset
+        vk::PhysicalDevicePortabilitySubsetFeaturesKHR,
+#endif
         vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT,
         vk::PhysicalDeviceTimelineSemaphoreFeaturesKHR,
         vk::PhysicalDeviceCustomBorderColorFeaturesEXT, vk::PhysicalDeviceIndexTypeUint8FeaturesEXT,
@@ -407,7 +410,9 @@ bool Instance::CreateDevice() {
     const vk::StructureChain properties_chain =
         physical_device
             .getProperties2<vk::PhysicalDeviceProperties2, vk::PhysicalDeviceDriverProperties,
+#ifdef VK_KHR_portability_subset
                             vk::PhysicalDevicePortabilitySubsetPropertiesKHR,
+#endif
                             vk::PhysicalDeviceExternalMemoryHostPropertiesEXT>();
     const vk::PhysicalDeviceDriverProperties driver =
         properties_chain.get<vk::PhysicalDeviceDriverProperties>();
@@ -459,7 +464,9 @@ bool Instance::CreateDevice() {
     const bool has_timeline_semaphores =
         add_extension(VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME, is_qualcomm || is_turnip,
                       "it is broken on Qualcomm drivers");
+#ifdef VK_KHR_portability_subset
     const bool has_portability_subset = add_extension(VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME);
+#endif
     const bool has_extended_dynamic_state =
         add_extension(VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME, is_arm || is_qualcomm,
                       "it is broken on Qualcomm and ARM drivers");
@@ -531,7 +538,9 @@ bool Instance::CreateDevice() {
                 .shaderClipDistance = features.shaderClipDistance,
             },
         },
+#ifdef VK_KHR_portability_subset
         vk::PhysicalDevicePortabilitySubsetFeaturesKHR{},
+#endif
         vk::PhysicalDeviceTimelineSemaphoreFeaturesKHR{},
         vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT{},
         vk::PhysicalDeviceCustomBorderColorFeaturesEXT{},
@@ -553,6 +562,7 @@ bool Instance::CreateDevice() {
         device_chain.get<structName>().feature = false;                                            \
     }
 
+#ifdef VK_KHR_portability_subset
     if (has_portability_subset) {
         FEAT_SET(vk::PhysicalDevicePortabilitySubsetFeaturesKHR, triangleFans,
                  triangle_fan_supported)
@@ -563,6 +573,7 @@ bool Instance::CreateDevice() {
     } else {
         device_chain.unlink<vk::PhysicalDevicePortabilitySubsetFeaturesKHR>();
     }
+#endif
 
     if (has_timeline_semaphores) {
         FEAT_SET(vk::PhysicalDeviceTimelineSemaphoreFeaturesKHR, timelineSemaphore,
