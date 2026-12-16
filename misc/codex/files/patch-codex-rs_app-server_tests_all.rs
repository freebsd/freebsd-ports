--- codex-rs/app-server/tests/all.rs.orig	2026-12-11 02:33:27 UTC
+++ codex-rs/app-server/tests/all.rs
@@ -1,3 +1,5 @@
+#![recursion_limit = "256"]
+
 #![allow(clippy::expect_used)]
 
 // Single integration test binary that aggregates all test modules.
