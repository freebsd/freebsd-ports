--- chrome/browser/ui/views/tabs/shared/new_tab_button.cc.orig	2026-12-02 00:03:02 UTC
+++ chrome/browser/ui/views/tabs/shared/new_tab_button.cc
@@ -47,7 +47,7 @@ NewTabButton::NewTabButton(BrowserWindowInterface* bro
 
   set_context_menu_controller(this);
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // On Linux, middle-clicking the New Tab Button triggers
   // paste and navigate, either to URLs or to search queries.
   SetTriggerableEventFlags(GetTriggerableEventFlags() |
@@ -119,7 +119,7 @@ void NewTabButton::NotifyClick(const ui::Event& event)
 
 void NewTabButton::NotifyClick(const ui::Event& event) {
   base::RecordAction(base::UserMetricsAction("NewTab_Button"));
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   if (event.IsMouseEvent()) {
     const ui::MouseEvent& mouse = static_cast<const ui::MouseEvent&>(event);
     if (mouse.IsOnlyMiddleMouseButton()) {
