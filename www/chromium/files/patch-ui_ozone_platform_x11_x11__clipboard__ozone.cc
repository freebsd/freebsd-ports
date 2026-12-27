--- ui/ozone/platform/x11/x11_clipboard_ozone.cc.orig	2026-12-22 13:31:19 UTC
+++ ui/ozone/platform/x11/x11_clipboard_ozone.cc
@@ -14,7 +14,7 @@
 #include "ui/base/clipboard/clipboard_constants.h"
 #include "ui/base/x/x11_clipboard_helper.h"
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "base/strings/string_view_util.h"
 #include "ui/base/clipboard/clipboard_util_linux.h"
 #include "ui/gfx/x/connection.h"
@@ -54,7 +54,7 @@ void X11ClipboardOzone::RequestClipboardData(
     PlatformClipboard::RequestDataClosure callback) {
   CHECK(!callback.is_null(), base::NotFatalUntil::M163);
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   if (mime_type == kMimeTypeUriList) {
     auto uri_list_atoms = helper_->GetAtomsForFormat(
         ClipboardFormatType::CustomPlatformType(kMimeTypeUriList));
@@ -86,7 +86,7 @@ void X11ClipboardOzone::RequestClipboardData(
                          std::move(callback)));
 }
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 void X11ClipboardOzone::OnPortalKeyRead(
     PlatformClipboard::RequestDataClosure callback,
     SelectionData selection_data) {
@@ -146,7 +146,7 @@ void X11ClipboardOzone::OnSelectionChanged(ClipboardBu
     clipboard_changed_callback_.Run(buffer);
 }
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 void X11ClipboardOzone::OnGetAvailableMimeTypesForPortal(
     ClipboardBuffer buffer,
     std::vector<x11::Atom> uri_list_atoms,
