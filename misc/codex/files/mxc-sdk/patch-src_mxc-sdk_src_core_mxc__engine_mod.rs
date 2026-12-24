--- src/mxc-sdk/src/core/mxc_engine/mod.rs.orig	2026-12-04 19:33:01 UTC
+++ src/mxc-sdk/src/core/mxc_engine/mod.rs
@@ -38,7 +38,7 @@ mod request_probe;
 mod probe;
 #[cfg(target_os = "windows")]
 mod request_probe;
-#[cfg(any(target_os = "windows", target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "windows", target_os = "linux", target_os = "freebsd", target_os = "macos"))]
 mod run;
 mod state_aware;
 #[cfg(target_os = "windows")]
@@ -54,7 +54,7 @@ pub use run::resolve_runner_for_audit;
 pub use request_probe::{probe_execution_request, ProbeFacts, ProbeOutput, UiCapabilitySupport};
 #[cfg(target_os = "windows")]
 pub use run::resolve_runner_for_audit;
-#[cfg(any(target_os = "windows", target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "windows", target_os = "linux", target_os = "freebsd", target_os = "macos"))]
 pub use run::{log_policy_hash, resolve_runner, run, ResolvedRunner};
 pub use state_aware::exec_state_aware_buffered_json as exec_state_aware_capture_json;
 pub use state_aware::{
