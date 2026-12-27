--- chrome/browser/ui/toolbar/avatar_toolbar_iph_controller.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/ui/toolbar/avatar_toolbar_iph_controller.cc
@@ -107,7 +107,7 @@ void AvatarToolbarIphController::MaybeShowSupervisedUs
 }
 
 void AvatarToolbarIphController::MaybeShowSupervisedUserProfileSignInIPHImpl() {
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   if (!ShouldShowAvatarToolbarIPH()) {
     return;
   }
