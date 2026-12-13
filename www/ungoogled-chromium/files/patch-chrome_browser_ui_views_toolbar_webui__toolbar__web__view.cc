--- chrome/browser/ui/views/toolbar/webui_toolbar_web_view.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/ui/views/toolbar/webui_toolbar_web_view.cc
@@ -597,7 +597,7 @@ void WebUIToolbarWebView::AddedToWidget() {
     if (features::IsWebUIExtensionsContainerEnabled()) {
       extensions_container_.Init(web_contents());
     }
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
     if (features::IsWebUIMediaButtonEnabled()) {
       media_control_.Init();
     }
@@ -1063,7 +1063,7 @@ MediaToolbarButton* WebUIToolbarWebView::GetMediaToolb
 }
 
 MediaToolbarButton* WebUIToolbarWebView::GetMediaToolbarButton() {
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   if (features::IsWebUIMediaButtonEnabled()) {
     return &media_control_;
   }
@@ -2100,7 +2100,7 @@ gfx::Size WebUIToolbarWebView::ComputeLayout(
                     battery_saver_control_.IsVisible();
     button_count += features::IsWebUIPerformanceInterventionButtonEnabled() &&
                     performance_intervention_control_.IsButtonShowing();
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
     button_count +=
         features::IsWebUIMediaButtonEnabled() && media_control_.IsVisible();
 #endif
