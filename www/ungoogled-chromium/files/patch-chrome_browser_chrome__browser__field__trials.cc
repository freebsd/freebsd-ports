--- chrome/browser/chrome_browser_field_trials.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/chrome_browser_field_trials.cc
@@ -61,7 +61,7 @@
 #include "chromeos/ash/services/multidevice_setup/public/cpp/first_run_field_trial.h"
 #endif
 
-#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "chrome/browser/first_run/first_run.h"
 #include "chrome/browser/signin/first_run_desktop_refresh_field_trial.h"
 #endif  // BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
@@ -101,7 +101,7 @@ void ChromeBrowserFieldTrials::SetUpClientSideFieldTri
   }
 #endif
 
-#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // This trial is client controlled on Mac and Linux because the first run
   // experience is shown on the very first run of Chrome. These platforms do not
   // support variations seed on the first run.
