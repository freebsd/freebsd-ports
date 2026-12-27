--- chrome/browser/ui/omnibox/omnibox_everywhere/omnibox_everywhere_window_drag_controller.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/ui/omnibox/omnibox_everywhere/omnibox_everywhere_window_drag_controller.cc
@@ -24,7 +24,7 @@
 #include "chrome/browser/ui/omnibox/omnibox_everywhere/mac_window_util.h"
 #elif BUILDFLAG(IS_WIN)
 #include "ui/views/widget/desktop_aura/desktop_drag_drop_client_win.h"
-#elif BUILDFLAG(IS_LINUX)
+#elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "ui/views/widget/desktop_aura/desktop_drag_drop_client_ozone.h"
 #endif
 
@@ -35,7 +35,7 @@ namespace {
 base::ScopedClosureRunner SuppressDataDragsForWindowMove() {
 #if BUILDFLAG(IS_WIN)
   return views::DesktopDragDropClientWin::ScopedSuppressForWindowMove();
-#elif BUILDFLAG(IS_LINUX)
+#elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   return views::DesktopDragDropClientOzone::ScopedSuppressForWindowMove();
 #else
   return base::ScopedClosureRunner();
