--- codex-rs/tui/src/clipboard_copy/primary.rs.orig	2026-12-11 02:33:27 UTC
+++ codex-rs/tui/src/clipboard_copy/primary.rs
@@ -1,11 +1,11 @@
 //! Local Linux PRIMARY selection. Never forward PRIMARY over SSH, tmux, or WSL.
 
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "freebsd"))]
 use super::ClipboardLease;
 use super::CopyOutcome;
 use std::time::Instant;
 
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "freebsd"))]
 pub(super) fn copy(
     text: &str,
     begin_delivery: impl FnOnce() -> Result<(), String>,
@@ -21,7 +21,7 @@ pub(super) fn copy(
     Ok(CopyOutcome::Copied(Some(ClipboardLease::native(clipboard))))
 }
 
-#[cfg(not(target_os = "linux"))]
+#[cfg(not(any(target_os = "linux", target_os = "freebsd")))]
 pub(super) fn copy(
     _text: &str,
     _begin_delivery: impl FnOnce() -> Result<(), String>,
@@ -29,7 +29,7 @@ pub(super) fn copy(
     Err("X11 primary selection unavailable".into())
 }
 
-#[cfg(target_os = "linux")]
+#[cfg(any(target_os = "linux", target_os = "freebsd"))]
 pub(super) fn read(deadline: Instant) -> Result<String, String> {
     use arboard::GetExtLinux;
     crate::clipboard_paste::text::native_result(
@@ -43,7 +43,7 @@ pub(super) fn read(deadline: Instant) -> Result<String
     )
 }
 
-#[cfg(not(target_os = "linux"))]
+#[cfg(not(any(target_os = "linux", target_os = "freebsd")))]
 pub(super) fn read(_deadline: Instant) -> Result<String, String> {
     Err("X11 primary selection unavailable".into())
 }
