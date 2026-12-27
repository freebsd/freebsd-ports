--- chrome/browser/web_applications/jobs/finalize_install_or_update_job.h.orig	2026-12-22 13:31:19 UTC
+++ chrome/browser/web_applications/jobs/finalize_install_or_update_job.h
@@ -138,7 +138,7 @@ class FinalizeInstallOrUpdateJob {
 
   static bool& DisableUserDisplayModeSyncMitigationsForTesting();
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // Returns whether a job with `options` asks the user to approve a launcher
   // through the XDG DynamicLauncher portal before committing the app. This
   // only happens when the portal is used at all (see
@@ -194,7 +194,7 @@ class FinalizeInstallOrUpdateJob {
   void RunCallbackAndResetLock(webapps::AppId app_id,
                                webapps::InstallResultCode code);
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   void OnPortalPreflightCompleted(std::optional<std::string> token);
 #endif  // BUILDFLAG(IS_LINUX)
 
@@ -217,7 +217,7 @@ class FinalizeInstallOrUpdateJob {
   std::unique_ptr<FinalizerDelegate> finalizer_delegate_;
   InstallFinalizedCallback callback_;
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   std::string portal_token_;
 #endif  // BUILDFLAG(IS_LINUX)
 
