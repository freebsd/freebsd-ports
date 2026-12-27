--- ui/base/x/x11_drag_context.cc.orig	2026-12-22 13:31:19 UTC
+++ ui/base/x/x11_drag_context.cc
@@ -14,7 +14,7 @@
 #include "ui/gfx/x/connection.h"
 #include "ui/gfx/x/xproto.h"
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "ui/base/clipboard/clipboard_constants.h"
 #include "ui/base/clipboard/clipboard_util_linux.h"
 #include "ui/base/x/selection_utils.h"
@@ -153,7 +153,7 @@ void XDragContext::OnSelectionNotify(const x11::Select
     scoped_refptr<base::RefCountedMemory> data;
     x11::Atom type = x11::Atom::None;
     if (GetRawBytesOfProperty(local_window_, property, &data, &type)) {
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
       // If the source provided a portal key, retrieve the files now.
       if (target == connection->GetAtom(kMimeTypePortalFileTransfer) ||
           target == connection->GetAtom(kMimeTypePortalFiles)) {
@@ -199,7 +199,7 @@ void XDragContext::RequestNextTargetOrComplete() {
   }
 }
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 void XDragContext::OnPortalPathsExtracted(std::vector<std::string> paths) {
   if (!paths.empty()) {
     auto data = base::MakeRefCounted<base::RefCountedString>(
