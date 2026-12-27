--- codex-rs/tui/src/clipboard_copy/worker.rs.orig	2026-12-11 02:33:27 UTC
+++ codex-rs/tui/src/clipboard_copy/worker.rs
@@ -467,7 +467,7 @@ impl ClipboardWorker {
                     frames.schedule_frame();
                 }
                 // Finish clipboard-manager handoff before disconnecting the response channel.
-                #[cfg(any(target_os = "linux", target_os = "openbsd"))]
+                #[cfg(any(target_os = "linux", target_os = "openbsd", target_os = "freebsd"))]
                 drop((lease, primary_lease));
                 drop(outgoing);
             })
