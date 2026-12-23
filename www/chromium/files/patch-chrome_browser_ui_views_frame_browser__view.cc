--- chrome/browser/ui/views/frame/browser_view.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/ui/views/frame/browser_view.cc
@@ -1772,7 +1772,7 @@ void BrowserView::Activate() {
     }
   }
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // Ozone platform windows ignore activation requests while unmapped, so
   // activating a window that was never shown would leave the previously active
   // window active. Show the window instead, which also activates it. This
@@ -2549,7 +2549,7 @@ void BrowserView::ToolbarSizeChanged(bool is_animating
 }
 
 void BrowserView::TabDraggingStatusChanged(bool is_dragging) {
-#if !BUILDFLAG(IS_LINUX)
+#if !BUILDFLAG(IS_LINUX) && !BUILDFLAG(IS_BSD)
   UpdateFastResizeForContentViews(is_dragging);
 
   if (!is_dragging) {
