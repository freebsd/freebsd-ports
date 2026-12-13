--- chrome/browser/ui/views/frame/browser_view.cc.orig	2026-12-12 11:01:29 UTC
+++ chrome/browser/ui/views/frame/browser_view.cc
@@ -2546,7 +2546,7 @@ void BrowserView::TabDraggingStatusChanged(bool is_dra
 }
 
 void BrowserView::TabDraggingStatusChanged(bool is_dragging) {
-#if !BUILDFLAG(IS_LINUX)
+#if !BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   UpdateFastResizeForContentViews(is_dragging);
 
   if (!is_dragging) {
