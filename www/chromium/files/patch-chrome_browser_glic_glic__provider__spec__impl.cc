--- chrome/browser/glic/glic_provider_spec_impl.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/glic/glic_provider_spec_impl.cc
@@ -206,7 +206,7 @@ class GeminiGlicProviderSpec final : public GlicProvid
       case GlicFeature::kCaptureRegion:
         return base::FeatureList::IsEnabled(features::kGlicCaptureRegion);
       case GlicFeature::kFirstRunShowcase:
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
         return base::FeatureList::IsEnabled(
             features::kFirstRunFeatureShowcaseGeminiStep);
 #else
