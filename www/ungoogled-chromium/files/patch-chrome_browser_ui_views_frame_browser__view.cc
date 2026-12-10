--- chrome/browser/ui/views/frame/browser_view.cc.orig	2026-12-09 13:05:12 UTC
+++ chrome/browser/ui/views/frame/browser_view.cc
@@ -2505,7 +2505,7 @@ void BrowserView::TabDraggingStatusChanged(bool is_dra
 }
 
 void BrowserView::TabDraggingStatusChanged(bool is_dragging) {
-#if !BUILDFLAG(IS_LINUX)
+#if !BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   UpdateFastResizeForContentViews(is_dragging);
 
   if (!is_dragging) {
