--- device/vr/openxr/openxr_render_loop.cc.orig	2026-12-02 00:03:02 UTC
+++ device/vr/openxr/openxr_render_loop.cc
@@ -1076,7 +1076,7 @@ void OpenXrRenderLoop::SubmitFrameDrawnIntoTexture(
 
   // No GPU fence: a CPU finish guarantees the WebGL write completed before the
   // binding reads the shared image. WaitOnFence is a no-op without a fence FD.
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // The finish is only needed if the flushed write left no fence to wait on.
   gpu::ClientSharedImage::WaitSyncTokenAndSignal(
       std::move(shared_images), std::move(combined_sync_tokens), gl,
@@ -1094,7 +1094,7 @@ void OpenXrRenderLoop::SubmitFrameDrawnIntoTexture(
 #endif
 }
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 void OpenXrRenderLoop::OnWebXrWritesFlushed(
     int16_t frame_index,
     std::vector<LayerId> updated_layers) {
