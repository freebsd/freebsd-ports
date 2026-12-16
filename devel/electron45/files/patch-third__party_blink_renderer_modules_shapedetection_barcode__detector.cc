--- third_party/blink/renderer/modules/shapedetection/barcode_detector.cc.orig	2026-12-10 03:38:08 UTC
+++ third_party/blink/renderer/modules/shapedetection/barcode_detector.cc
@@ -41,7 +41,7 @@ BASE_FEATURE(kBarcodeDetectorDownscaleOversizedImages,
 // passing to the barcode detection service.
 BASE_FEATURE(kBarcodeDetectorDownscaleOversizedImages,
 #if BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_LINUX) || \
-    BUILDFLAG(IS_WIN)
+    BUILDFLAG(IS_WIN) || BUILDFLAG(IS_BSD)
              base::FEATURE_ENABLED_BY_DEFAULT
 #else
              base::FEATURE_DISABLED_BY_DEFAULT
