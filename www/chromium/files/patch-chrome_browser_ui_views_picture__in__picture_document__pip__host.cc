--- chrome/browser/ui/views/picture_in_picture/document_pip_host.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/ui/views/picture_in_picture/document_pip_host.cc
@@ -74,7 +74,7 @@
 #include "chrome/browser/ui/views/picture_in_picture/document_pip_native_widget_mac.h"
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "chrome/browser/ui/views/picture_in_picture/document_pip_native_widget_aura_linux.h"
 #endif
 
@@ -337,7 +337,7 @@ void DocumentPipHost::CreateAndShowPipWindow(
   // primary display's origin.
   params.bounds = initial_bounds;
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   widget_ = CreateDocumentPipWidgetLinux(this, params);
 #else
   widget_ = std::make_unique<views::Widget>();
