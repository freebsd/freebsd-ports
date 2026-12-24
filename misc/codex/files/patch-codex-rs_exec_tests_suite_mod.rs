--- codex-rs/exec/tests/suite/mod.rs.orig	2026-12-23 00:05:39 UTC
+++ codex-rs/exec/tests/suite/mod.rs
@@ -18,6 +18,7 @@ mod resume;
 mod output_schema;
 mod prompt_stdin;
 mod resume;
+#[cfg(not(target_os = "freebsd"))]
 mod sandbox;
 #[cfg(target_os = "macos")]
 mod seatbelt;
