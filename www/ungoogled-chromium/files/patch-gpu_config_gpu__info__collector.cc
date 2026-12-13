--- gpu/config/gpu_info_collector.cc.orig	2026-12-02 00:03:02 UTC
+++ gpu/config/gpu_info_collector.cc
@@ -368,7 +368,7 @@ void ReportWebGPUSupportMetrics(dawn::native::Instance
 
 void ReportWebGPUSupportMetrics(dawn::native::Instance* instance) {
   static BASE_FEATURE(kCollectWebGPUSupportMetrics,
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
                       base::FEATURE_DISABLED_BY_DEFAULT);
 #else
                       base::FEATURE_ENABLED_BY_DEFAULT);
@@ -1006,7 +1006,7 @@ void CollectDawnInfo(const gpu::GpuPreferences& gpu_pr
 #if BUILDFLAG(IS_WIN)
       {wgpu::FeatureLevel::Compatibility, wgpu::BackendType::D3D11},
 #endif
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_MAC)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_BSD)
       {wgpu::FeatureLevel::Compatibility, wgpu::BackendType::OpenGL},
 #endif
   };
