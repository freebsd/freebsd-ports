--- media/gpu/gpu_video_encode_accelerator_factory.cc.orig	2026-12-02 00:03:02 UTC
+++ media/gpu/gpu_video_encode_accelerator_factory.cc
@@ -78,7 +78,7 @@ std::unique_ptr<VideoEncodeAccelerator> CreateVaapiVEA
     const gpu::GpuPreferences&,
     const gpu::GpuDriverBugWorkarounds&,
     const gpu::GPUInfo::GPUDevice&) {
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   if (!base::FeatureList::IsEnabled(kAcceleratedVideoEncodeLinux)) {
     return nullptr;
   }
