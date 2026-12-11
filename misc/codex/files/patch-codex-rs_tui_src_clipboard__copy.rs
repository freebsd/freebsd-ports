--- codex-rs/tui/src/clipboard_copy.rs.orig	2026-12-11 02:33:27 UTC
+++ codex-rs/tui/src/clipboard_copy.rs
@@ -9,7 +9,7 @@
 //! Wayland clipboard, but host delivery remains unconfirmed. Other sessions also copy natively
 //! because terminal writes have no delivery acknowledgement.
 //!
-//! On Linux and OpenBSD, the copy worker retains the native clipboard handle
+//! On Linux, FreeBSD and OpenBSD, the copy worker retains the native clipboard handle
 //! so it can serve paste requests after the copy finishes.
 //!
 //! Empty selections fail without modifying a clipboard.
@@ -145,12 +145,12 @@ pub(crate) struct ClipboardLease {
 /// X11 and some Wayland compositors rely on the owning process to serve the
 /// clipboard contents. Keep the lease on the worker so it outlives the copy UI.
 pub(crate) struct ClipboardLease {
-    #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+    #[cfg(any(target_os = "linux", target_os = "freebsd", target_os = "openbsd"))]
     _clipboard: Option<arboard::Clipboard>,
 }
 
 impl ClipboardLease {
-    #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+    #[cfg(any(target_os = "linux", target_os = "freebsd", target_os = "openbsd"))]
     fn native(clipboard: arboard::Clipboard) -> Self {
         Self {
             _clipboard: Some(clipboard),
@@ -160,7 +160,7 @@ impl ClipboardLease {
     #[cfg(test)]
     pub(crate) fn test() -> Self {
         Self {
-            #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+            #[cfg(any(target_os = "linux", target_os = "freebsd", target_os = "openbsd"))]
             _clipboard: None,
         }
     }
@@ -288,11 +288,11 @@ fn arboard_copy(
         None => clipboard.set_text(text),
     }
     .map_err(|e| format!("failed to set clipboard text: {e}"))?;
-    #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+    #[cfg(any(target_os = "linux", target_os = "freebsd", target_os = "openbsd"))]
     {
         Ok(Some(ClipboardLease::native(clipboard)))
     }
-    #[cfg(not(any(target_os = "linux", target_os = "openbsd")))]
+    #[cfg(not(any(target_os = "linux", target_os = "freebsd", target_os = "openbsd")))]
     {
         Ok(None)
     }
