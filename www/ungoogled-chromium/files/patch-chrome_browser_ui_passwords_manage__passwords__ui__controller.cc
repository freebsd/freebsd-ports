--- chrome/browser/ui/passwords/manage_passwords_ui_controller.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/ui/passwords/manage_passwords_ui_controller.cc
@@ -130,7 +130,7 @@ using enum password_manager::PasswordForm::Store;
 using Logger = autofill::SavePasswordProgressLogger;
 using enum password_manager::PasswordForm::Store;
 
-#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 // Should be kept in sync with constant declared in
 // bubble_controllers/relaunch_chrome_bubble_controller.cc.
 constexpr int kMaxNumberOfTimesKeychainErrorBubbleIsShown = 3;
@@ -672,7 +672,7 @@ void ManagePasswordsUIController::OnKeychainError() {
 }
 
 void ManagePasswordsUIController::OnKeychainError() {
-#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   CHECK(!dialog_controller_);
   PrefService* prefs =
       Profile::FromBrowserContext(web_contents()->GetBrowserContext())
