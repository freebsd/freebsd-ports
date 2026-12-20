--- third_party/blink/renderer/modules/shapedetection/barcode_detector.cc.orig	2026-12-19 06:18:11 UTC
+++ third_party/blink/renderer/modules/shapedetection/barcode_detector.cc
@@ -40,7 +40,7 @@ BASE_FEATURE(kBarcodeDetectorDownscaleOversizedImages,
 // When enabled, images larger than kMaxImageDimension are downscaled before
 // passing to the barcode detection service.
 BASE_FEATURE(kBarcodeDetectorDownscaleOversizedImages,
-#if BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_LINUX) || \
+#if BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD) || \
     BUILDFLAG(IS_WIN)
              base::FEATURE_ENABLED_BY_DEFAULT
 #else
