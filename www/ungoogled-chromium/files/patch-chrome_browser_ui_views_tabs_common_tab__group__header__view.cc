--- chrome/browser/ui/views/tabs/common/tab_group_header_view.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/ui/views/tabs/common/tab_group_header_view.cc
@@ -486,7 +486,7 @@ void TabGroupHeaderView::OnMouseExited(const ui::Mouse
 
 void TabGroupHeaderView::OnMouseExited(const ui::MouseEvent& event) {
   UpdateEditorBubbleButtonVisibility(
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
       // Bypasses the synchronous IsMouseHovered() check which can be stale on
       // Linux Wayland/X11 due to asynchronous cursor updates during mouse exit
       // events.
