--- chrome/browser/ui/views/compose/compose_dialog_view.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/ui/views/compose/compose_dialog_view.cc
@@ -161,7 +161,7 @@ void ComposeDialogView::OnBeforeBubbleWidgetInit(
     views::Widget::InitParams* params,
     views::Widget* widget) const {
   WebUIBubbleDialogView::OnBeforeBubbleWidgetInit(params, widget);
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // In linux, windows may be clipped to their anchors' bounds,
   // resulting in visual errors, unless they use accelerated rendering. See
   // crbug.com/40912626 for details.
