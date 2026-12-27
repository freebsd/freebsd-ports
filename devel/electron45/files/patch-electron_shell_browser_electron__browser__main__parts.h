--- electron/shell/browser/electron_browser_main_parts.h.orig	2026-12-18 01:47:37 UTC
+++ electron/shell/browser/electron_browser_main_parts.h
@@ -100,7 +100,7 @@ class ElectronBrowserMainParts : public content::Brows
   Browser* browser() { return browser_.get(); }
   BrowserProcessImpl* browser_process() { return fake_browser_process_.get(); }
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // Exits the browser cleanly when the display server or D-Bus session bus
   // disconnects, with a watchdog fallback if shutdown hangs.
   static void ExitOnSessionLoss();
@@ -150,7 +150,7 @@ class ElectronBrowserMainParts : public content::Brows
   std::unique_ptr<display::Screen> screen_;
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   void JoinSystemFontConfigInit();
 
   base::PlatformThreadHandle system_fontconfig_thread_;
