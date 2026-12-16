--- chrome/browser/headless/test/headless_mode_protocol_browsertest.cc.orig	2026-12-10 03:39:03 UTC
+++ chrome/browser/headless/test/headless_mode_protocol_browsertest.cc
@@ -372,7 +372,7 @@ HEADLESS_MODE_PROTOCOL_TEST(DocumentVisibilityStatePop
                             "shared/document-visibility-state-popup.js")
 
 // Headless Mode uses Ozone only when running on Linux.
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 HEADLESS_MODE_PROTOCOL_TEST(OzoneScreenSizeOverride,
                             "sanity/ozone-screen-size-override.js")
 #endif
@@ -511,14 +511,14 @@ HEADLESS_MODE_PROTOCOL_TEST(
 
 // Headless Mode only disables GPU by default on Linux (where Ozone/Headless is
 // used).
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 HEADLESS_MODE_PROTOCOL_TEST(WebGLAndWebGPUDisabledByDefault,
                             "shared/webgl-and-webgpu-disabled-by-default.js")
 
 HEADLESS_MODE_PROTOCOL_TEST(
     WebGLAndWebGPUDisabledWithoutSwiftShader,
     "shared/webgl-and-webgpu-disabled-without-swiftshader.js")
-#endif  // BUILDFLAG(IS_LINUX)
+#endif  // BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 
 HEADLESS_MODE_PROTOCOL_TEST(PopupWindowHasOpener,
                             "shared/popup-window-has-opener.js")
