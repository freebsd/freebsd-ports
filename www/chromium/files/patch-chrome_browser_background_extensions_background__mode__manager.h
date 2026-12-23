--- chrome/browser/background/extensions/background_mode_manager.h.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/background/extensions/background_mode_manager.h
@@ -36,7 +36,7 @@
 #include "chrome/browser/startup/startup_launch_manager.h"
 #endif
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
 #include "base/types/expected.h"
 
 namespace dbus_xdg {
@@ -138,7 +138,7 @@ class BackgroundModeManager : public BrowserCollection
     return client_installed_notifications_;
   }
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   // Allows injecting a fake portal client in tests.
   void SetBackgroundPortalClientForTesting(
       std::unique_ptr<dbus_xdg::BackgroundPortalClient> portal_client);
@@ -489,7 +489,7 @@ class BackgroundModeManager : public BrowserCollection
   // Set to true when background mode is suspended.
   bool background_mode_suspended_ = false;
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   // Synchronizes background permission and autostart configuration with
   // xdg-desktop-portal on Linux when in a sandboxed environment. Does nothing
   // until background mode has been entered once in this session.
