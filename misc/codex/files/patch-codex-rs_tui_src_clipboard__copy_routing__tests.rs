--- codex-rs/tui/src/clipboard_copy/routing_tests.rs.orig	2026-12-11 02:33:27 UTC
+++ codex-rs/tui/src/clipboard_copy/routing_tests.rs
@@ -234,7 +234,7 @@ fn confirmed_copy_without_new_lease_preserves_native_o
     assert!(lease.is_some());
 }
 
-#[cfg(any(target_os = "linux", target_os = "openbsd"))]
+#[cfg(any(target_os = "linux", target_os = "freebsd", target_os = "openbsd"))]
 #[test]
 #[ignore = "writes to a disposable X11 display without a clipboard manager"]
 fn native_copy_keeps_text_and_html_available_after_the_write() {
