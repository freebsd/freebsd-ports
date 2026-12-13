--- chrome/browser/ui/views/profiles/signin_view_controller_delegate_views.h.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/ui/views/profiles/signin_view_controller_delegate_views.h
@@ -54,7 +54,7 @@ class SigninViewControllerDelegateViews
   SigninViewControllerDelegateViews& operator=(
       const SigninViewControllerDelegateViews&) = delete;
 
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   static std::unique_ptr<views::WebView> CreateHistorySyncOptInWebView(
       BrowserWindowInterface* browser,
       bool should_close_modal_dialog,
@@ -83,7 +83,7 @@ class SigninViewControllerDelegateViews
       SignoutConfirmationCallback callback);
 #endif  // BUILDFLAG(ENABLE_DICE_SUPPORT)
 
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   static std::unique_ptr<views::WebView>
   CreateManagedUserNoticeConfirmationWebView(
       BrowserWindowInterface& browser,
@@ -149,7 +149,7 @@ class SigninViewControllerDelegateViews
       int dialog_height,
       std::optional<int> dialog_width);
 
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // Deletes the ephemeral profile when cancelling the local profile creation
   // dialog.
   void DeleteProfileOnCancel();
