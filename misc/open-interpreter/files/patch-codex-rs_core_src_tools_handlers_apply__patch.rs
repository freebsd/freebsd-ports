--- codex-rs/core/src/tools/handlers/apply_patch.rs.orig	2026-12-06 15:19:06 UTC
+++ codex-rs/core/src/tools/handlers/apply_patch.rs
@@ -44,6 +44,7 @@ use codex_exec_server::ExecutorFileSystem;
 use codex_apply_patch::Hunk;
 use codex_apply_patch::StreamingPatchParser;
 use codex_exec_server::ExecutorFileSystem;
+use codex_exec_server::FileSystemSandboxContext;
 use codex_features::Feature;
 use codex_protocol::models::AdditionalPermissionProfile;
 use codex_protocol::models::FileSystemPermissions;
@@ -73,6 +74,23 @@ fn apply_patch_file_update_mode(turn: &TurnContext) ->
     }
 }
 
+pub(crate) fn apply_patch_file_system_sandbox<'a>(
+    environment: &TurnEnvironment,
+    sandbox: Option<&'a FileSystemSandboxContext>,
+) -> Option<&'a FileSystemSandboxContext> {
+    if cfg!(any(target_os = "openbsd", target_os = "freebsd"))
+        && !environment.environment.is_remote()
+        && environment
+            .permission_profile_with_workspace_roots()
+            .file_system_sandbox_policy()
+            .has_full_disk_read_access()
+    {
+        None
+    } else {
+        sandbox
+    }
+}
+
 /// Handles freeform `apply_patch` requests and routes verified patches to the
 /// selected environment filesystem.
 #[derive(Default)]
@@ -406,7 +424,7 @@ impl ApplyPatchHandler {
             turn_environment.cwd(),
             apply_patch_file_update_mode(&turn),
             fs.as_ref(),
-            Some(&sandbox),
+            apply_patch_file_system_sandbox(turn_environment, Some(&sandbox)),
         )
         .await
         {
@@ -516,7 +534,7 @@ pub(crate) async fn intercept_apply_patch(
         cwd,
         apply_patch_file_update_mode(turn),
         fs,
-        Some(&sandbox),
+        apply_patch_file_system_sandbox(&turn_environment, Some(&sandbox)),
     )
     .await
     {
