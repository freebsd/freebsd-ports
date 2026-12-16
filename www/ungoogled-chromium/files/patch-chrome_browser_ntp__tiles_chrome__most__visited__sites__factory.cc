--- chrome/browser/ntp_tiles/chrome_most_visited_sites_factory.cc.orig	2026-11-30 23:13:45 UTC
+++ chrome/browser/ntp_tiles/chrome_most_visited_sites_factory.cc
@@ -49,7 +49,7 @@ bool ShouldCreateEnterpriseShortcutsManager() {
 }
 bool ShouldCreateEnterpriseShortcutsManager() {
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || \
-    BUILDFLAG(IS_CHROMEOS)
+    BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
   return true;
 #else
   return false;
