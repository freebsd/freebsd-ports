--- third_party/blink/renderer/modules/webgpu/gpu_canvas_context_test.cc.orig	2026-12-05 05:00:01 UTC
+++ third_party/blink/renderer/modules/webgpu/gpu_canvas_context_test.cc
@@ -176,7 +176,7 @@ TEST_F(GPUCanvasContextTest, PaintRenderingResultsToSn
   // Currently, PaintRenderingResultsToSnapshot() returns a snapshot of the
   // uncleared resource provider (except on Linux for kFrontBuffer).
   EXPECT_NE(context->PaintRenderingResultsToSnapshot(kBackBuffer), nullptr);
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   EXPECT_EQ(context->PaintRenderingResultsToSnapshot(kFrontBuffer), nullptr);
 #else
   EXPECT_NE(context->PaintRenderingResultsToSnapshot(kFrontBuffer), nullptr);
