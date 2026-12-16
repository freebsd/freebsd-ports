--- codex-rs/features/src/lib.rs.orig	2026-12-03 13:36:55 UTC
+++ codex-rs/features/src/lib.rs
@@ -1045,7 +1045,8 @@ pub const FEATURES: &[FeatureSpec] = &[
         id: Feature::ContentItemKinds,
         key: "content_item_kinds",
         stage: Stage::Stable,
-        default_enabled: true,
+        // FreeBSD has no packaged daemon or native PID-management backend.
+        default_enabled: !cfg!(target_os = "freebsd"),
     },
     FeatureSpec {
         id: Feature::ExecutedToolCallMetadata,
