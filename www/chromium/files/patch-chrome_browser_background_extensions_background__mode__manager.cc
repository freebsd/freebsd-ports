--- chrome/browser/background/extensions/background_mode_manager.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/background/extensions/background_mode_manager.cc
@@ -80,7 +80,7 @@
 #include "chrome/browser/win/app_icon.h"
 #endif
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
 #include "base/nix/xdg_util.h"
 #include "chrome/browser/shell_integration_linux.h"
 #include "components/dbus/xdg/background_portal.h"
@@ -359,7 +359,7 @@ BackgroundModeManager::~BackgroundModeManager() {
 // static
 void BackgroundModeManager::RegisterPrefs(PrefRegistrySimple* registry) {
   registry->RegisterBooleanPref(prefs::kBackgroundModeEnabled, true);
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   registry->RegisterBooleanPref(prefs::kBackgroundModePortalAutostartGranted,
                                 false);
 #endif
@@ -486,7 +486,7 @@ void BackgroundModeManager::OnExtensionsReady(Profile*
   // never called).
   startup_launch_client_.SetLaunchOnStartup(ShouldLaunchOnStartup());
 #endif
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   MaybeClearStalePortalAutostart();
 #endif
 
@@ -509,7 +509,7 @@ void BackgroundModeManager::OnBackgroundModeEnabledPre
   } else {
     DisableBackgroundMode();
   }
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   SynchronizeBackgroundPortalState();
 #endif
 }
@@ -576,7 +576,7 @@ void BackgroundModeManager::OnProfileWillBeRemoved(
   // background apps installed.
   startup_launch_client_.SetLaunchOnStartup(ShouldLaunchOnStartup());
 #endif
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   // As above, only update the portal's autostart state on profile deletion.
   SynchronizeBackgroundPortalState();
 #endif
@@ -733,7 +733,7 @@ void BackgroundModeManager::StartBackgroundMode() {
 
   UpdateKeepAliveAndTrayIcon();
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   SynchronizeBackgroundPortalState();
 #endif
 }
@@ -743,7 +743,7 @@ void BackgroundModeManager::EndBackgroundMode() {
     return;
   }
   in_background_mode_ = false;
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   portal_status_set_ = false;
 #endif
 
@@ -843,7 +843,7 @@ void BackgroundModeManager::OnClientsChanged(
       OnBackgroundClientInstalled(name);
     }
   }
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   SynchronizeBackgroundPortalState();
 #endif
 }
@@ -874,7 +874,7 @@ bool BackgroundModeManager::HasPersistentBackgroundCli
 }
 
 bool BackgroundModeManager::ShouldBeInBackgroundMode() const {
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
   if (portal_denied_) {
     return false;
   }
@@ -927,7 +927,7 @@ gfx::ImageSkia GetStatusTrayIcon() {
   }
 
   return family->CreateExact(size).AsImageSkia();
-#elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS)
+#elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
   return *ui::ResourceBundle::GetSharedInstance().GetImageSkiaNamed(
       IDR_PRODUCT_LOGO_128);
 #elif BUILDFLAG(IS_MAC)
@@ -1100,7 +1100,7 @@ bool BackgroundModeManager::IsBackgroundModePrefEnable
   return service->GetBoolean(prefs::kBackgroundModeEnabled);
 }
 
-#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)) && BUILDFLAG(USE_DBUS)
 void BackgroundModeManager::SetBackgroundPortalClientForTesting(
     std::unique_ptr<dbus_xdg::BackgroundPortalClient> portal_client) {
   background_portal_client_ = std::move(portal_client);
