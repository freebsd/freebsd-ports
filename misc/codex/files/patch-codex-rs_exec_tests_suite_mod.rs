--- codex-rs/exec/tests/suite/mod.rs.orig	2026-12-11 02:33:27 UTC
+++ codex-rs/exec/tests/suite/mod.rs
@@ -17,6 +17,7 @@ mod resume;
 mod output_schema;
 mod prompt_stdin;
 mod resume;
+#[cfg(not(target_os = "freebsd"))]
 mod sandbox;
 #[cfg(target_os = "macos")]
 mod seatbelt;
