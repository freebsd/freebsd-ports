--- chrome/browser/glic/public/provider_features.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/glic/public/provider_features.cc
@@ -80,7 +80,7 @@ BASE_FEATURE(kGlicCaptureRegion,
 #endif
 );
 
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 BASE_FEATURE(kFirstRunFeatureShowcaseGeminiStep,
              base::FEATURE_DISABLED_BY_DEFAULT);
 #endif  // BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
