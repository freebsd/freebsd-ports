--- chrome/browser/ui/views/location_bar/webui_location_bar.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/ui/views/location_bar/webui_location_bar.cc
@@ -639,7 +639,7 @@ gfx::Size WebUILocationBar::PreferredSize() const {
   constexpr int kPreferredWidth = 258;
 #elif BUILDFLAG(IS_MAC)
   constexpr int kPreferredWidth = 292;
-#elif BUILDFLAG(IS_LINUX)
+#elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   constexpr int kPreferredWidth = 358;
 #elif BUILDFLAG(IS_CHROMEOS)
   constexpr int kPreferredWidth = 284;
