--- codex-rs/tui/src/terminal_capabilities.rs.orig	2026-12-11 02:33:27 UTC
+++ codex-rs/tui/src/terminal_capabilities.rs
@@ -357,8 +357,19 @@ pub(crate) use primary::detect_primary_selection;
 #[cfg(target_os = "linux")]
 pub(crate) use primary::detect_primary_selection;
 
-#[cfg(not(target_os = "linux"))]
+#[cfg(target_os = "freebsd")]
 pub(crate) fn detect_primary_selection() -> std::sync::Arc<std::sync::atomic::AtomicBool> {
+    // Local X11 only: the Linux probe relies on abstract sockets and SO_PEERCRED.
+    let available = !is_ssh_session()
+        && !is_tmux_session()
+        && !matches!(paste_owner(), PasteOwner::Terminal(_))
+        && std::env::var_os("DISPLAY").is_some()
+        && std::env::var_os("WAYLAND_DISPLAY").is_none();
+    std::sync::Arc::new(std::sync::atomic::AtomicBool::new(available))
+}
+
+#[cfg(not(any(target_os = "linux", target_os = "freebsd")))]
+pub(crate) fn detect_primary_selection() -> std::sync::Arc<std::sync::atomic::AtomicBool> {
     Default::default()
 }
 
