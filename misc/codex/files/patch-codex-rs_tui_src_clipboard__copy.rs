--- codex-rs/tui/src/clipboard_copy.rs.orig	2026-12-11 02:33:27 UTC
+++ codex-rs/tui/src/clipboard_copy.rs
@@ -145,12 +145,12 @@ pub(crate) struct ClipboardLease {
 /// X11 and some Wayland compositors rely on the owning process to serve the
 /// clipboard contents. Keep the lease on the worker so it outlives the copy UI.
 pub(crate) struct ClipboardLease {
-    #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+    #[cfg(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd"))]
     _clipboard: Option<arboard::Clipboard>,
 }
 
 impl ClipboardLease {
-    #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+    #[cfg(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd"))]
     fn native(clipboard: arboard::Clipboard) -> Self {
         Self {
             _clipboard: Some(clipboard),
@@ -160,7 +160,7 @@ impl ClipboardLease {
     #[cfg(test)]
     pub(crate) fn test() -> Self {
         Self {
-            #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+            #[cfg(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd"))]
             _clipboard: None,
         }
     }
@@ -288,11 +288,11 @@ fn arboard_copy(
         None => clipboard.set_text(text),
     }
     .map_err(|e| format!("failed to set clipboard text: {e}"))?;
-    #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+    #[cfg(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd"))]
     {
         Ok(Some(ClipboardLease::native(clipboard)))
     }
-    #[cfg(not(any(target_os = "linux", target_os = "openbsd")))]
+    #[cfg(not(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd")))]
     {
         Ok(None)
     }
