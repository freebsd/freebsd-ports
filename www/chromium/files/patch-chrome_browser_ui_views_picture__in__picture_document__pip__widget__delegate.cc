--- chrome/browser/ui/views/picture_in_picture/document_pip_widget_delegate.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/ui/views/picture_in_picture/document_pip_widget_delegate.cc
@@ -15,7 +15,7 @@
 #include "content/public/browser/web_contents.h"
 #include "ui/views/view_utils.h"
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "chrome/browser/ui/views/picture_in_picture/document_pip_frame_view_linux.h"
 #include "ui/aura/window_tree_host_platform.h"
 #include "ui/platform_window/platform_window.h"  // nogncheck
@@ -56,7 +56,7 @@ std::u16string DocumentPipWidgetDelegate::GetWindowTit
 
 std::unique_ptr<views::FrameView> DocumentPipWidgetDelegate::CreateFrameView(
     views::Widget* widget) {
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   auto* platform_window =
       aura::WindowTreeHostPlatform::GetHostForWindow(widget->GetNativeWindow())
           ->platform_window();
