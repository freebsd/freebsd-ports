--- chrome/browser/web_applications/os_integration/shortcut_sub_manager.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/web_applications/os_integration/shortcut_sub_manager.cc
@@ -197,7 +197,7 @@ void ShortcutSubManager::Execute(
     return;
   }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_BSD)
   // Protocol and file handler update detection. Shortcuts need to be updated in
   // these cases on Linux & Mac because the shortcut itself includes the
   // protocol and file handling metadata.
@@ -251,7 +251,7 @@ void ShortcutSubManager::CreateShortcut(
   locations.applications_menu_location = APP_MENU_LOCATION_SUBDIR_CHROMEAPPS;
   locations.in_quick_launch_bar = options.add_to_quick_launch_bar;
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   shortcut_info->portal_token = options.portal_token;
 #endif  // BUILDFLAG(IS_LINUX)
 
