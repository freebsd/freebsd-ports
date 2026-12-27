--- chrome/browser/ui/tabs/tab_dialog_manager.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/ui/tabs/tab_dialog_manager.cc
@@ -91,7 +91,7 @@ bool PlatformClipsChildrenToViewport() {
 }
 
 bool PlatformClipsChildrenToViewport() {
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   return true;
 #else
   return false;
