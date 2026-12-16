--- chrome/browser/web_applications/os_integration/shortcut_sub_manager.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/web_applications/os_integration/shortcut_sub_manager.cc
@@ -197,7 +197,7 @@ void ShortcutSubManager::Execute(
     return;
   }
 
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_BSD)
   // Protocol and file handler update detection. Shortcuts need to be updated in
   // these cases on Linux & Mac because the shortcut itself includes the
   // protocol and file handling metadata.
