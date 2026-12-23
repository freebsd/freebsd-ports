--- chrome/browser/glic/public/provider_features.h.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/glic/public/provider_features.h
@@ -66,7 +66,7 @@ PopulateSelectionInlineCueFeatureParams(const base::Fe
 // GlicFeature::kCaptureRegion.
 BASE_DECLARE_FEATURE(kGlicCaptureRegion);
 
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 // The Gemini step of the first run feature showcase. This feature is a no-op
 // unless the first run desktop revamp is enabled. See
 // GlicFeature::kFirstRunShowcase.
