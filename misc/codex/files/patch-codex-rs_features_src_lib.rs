--- codex-rs/features/src/lib.rs.orig	2026-12-23 00:05:39 UTC
+++ codex-rs/features/src/lib.rs
@@ -1298,7 +1298,8 @@ pub const FEATURES: &[FeatureSpec] = &[
         audience: Audience::General,
         key: "daemon_auto_start",
         stage: Stage::Stable,
-        default_enabled: true,
+        // FreeBSD has no packaged daemon or native PID-management backend.
+        default_enabled: !cfg!(target_os = "freebsd"),
     },
     FeatureSpec {
         id: Feature::TuiWorkspace,
