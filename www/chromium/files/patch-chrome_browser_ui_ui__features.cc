--- chrome/browser/ui/ui_features.cc.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/ui/ui_features.cc
@@ -90,7 +90,7 @@ BASE_FEATURE(kFindInPageSkipViewport, base::FEATURE_DI
 BASE_FEATURE(kKeyboardLockHeldEscExitsTabFullscreen,
              base::FEATURE_ENABLED_BY_DEFAULT);
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 // Gives browser windows of non-default profiles their own identity for the
 // desktop environment: the X11 WM_CLASS res_name and the Wayland app_id are set
 // to a per-profile desktop entry ID (e.g. "google-chrome-Profile_1"), so the
@@ -214,7 +214,7 @@ bool ShouldUseActionsForBrowserCommands() {
          base::FeatureList::IsEnabled(kAppMenuGlowUp);
 }
 
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 BASE_FEATURE(kDseIntegrity, base::FEATURE_ENABLED_BY_DEFAULT);
 
 // Enables the dialog shown when user feedback is disabled.
@@ -429,7 +429,7 @@ BASE_FEATURE(kTabsFromOtherDevicesSidePanel, base::FEA
 
 BASE_FEATURE(kNonMilestoneUpdateToast, base::FEATURE_ENABLED_BY_DEFAULT);
 
-#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 BASE_FEATURE(kRespectShouldTriggerSessionRestoreOnDesktop,
              base::FEATURE_ENABLED_BY_DEFAULT);
 
