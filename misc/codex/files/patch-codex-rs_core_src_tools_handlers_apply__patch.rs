--- codex-rs/core/src/tools/handlers/apply_patch.rs.orig	2026-12-11 02:33:27 UTC
+++ codex-rs/core/src/tools/handlers/apply_patch.rs
@@ -50,6 +50,7 @@ use codex_async_utils::OrCancelExt;
 use codex_apply_patch::Hunk;
 use codex_apply_patch::StreamingPatchParser;
 use codex_async_utils::OrCancelExt;
+use codex_exec_server::FileSystemSandboxContext;
 use codex_features::Feature;
 use codex_protocol::models::AdditionalPermissionProfile;
 use codex_protocol::models::FileSystemPermissions;
@@ -64,6 +65,23 @@ const APPLY_PATCH_ARGUMENT_DIFF_BUFFER_INTERVAL: Durat
 use codex_utils_path_uri::PathUri;
 
 const APPLY_PATCH_ARGUMENT_DIFF_BUFFER_INTERVAL: Duration = Duration::from_millis(500);
+
+pub(crate) fn apply_patch_file_system_sandbox<'a>(
+    environment: &TurnEnvironment,
+    sandbox: Option<&'a FileSystemSandboxContext>,
+) -> Option<&'a FileSystemSandboxContext> {
+    if cfg!(any(target_os = "openbsd", target_os = "freebsd"))
+        && !environment.environment().is_remote()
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
 
 /// Handles freeform `apply_patch` requests and routes verified patches to the
 /// selected environment filesystem.
@@ -526,8 +544,9 @@ pub(crate) async fn prepare_intercepted_patch(
         .turn
         .granted_permissions(&turn_environment.selection.environment_id);
     let sandbox = turn_environment.sandbox_context(grants);
+    let verification_sandbox = apply_patch_file_system_sandbox(turn_environment, Some(&sandbox));
     let (patch_cwd, physical_cwd) =
-        codex_apply_patch::checked_patch_cwd(cwd, workdir.as_deref(), fs.as_ref(), Some(&sandbox))
+        codex_apply_patch::checked_patch_cwd(cwd, workdir.as_deref(), fs.as_ref(), verification_sandbox)
             .await
             .map_err(patch_verification_error)?;
     let hook_use_id = uuid::Uuid::now_v7().to_string();
@@ -580,7 +599,7 @@ pub(crate) async fn prepare_intercepted_patch(
             args = updated_args;
         }
     }
-    args.check_patch_parents(&patch_cwd, &physical_cwd, fs.as_ref(), Some(&sandbox))
+    args.check_patch_parents(&patch_cwd, &physical_cwd, fs.as_ref(), verification_sandbox)
         .await
         .map_err(patch_verification_error)?;
     let request =
@@ -608,7 +627,8 @@ async fn prepare_parsed_patch(
 ) -> Result<ApplyPatchRequest, FunctionCallError> {
     let fs = turn_environment.environment().get_filesystem();
     let sandbox = turn_environment.sandbox_context(/*additional_permissions*/ None);
-    let action = codex_apply_patch::verify_apply_patch_args(args, cwd, fs.as_ref(), Some(&sandbox))
+    let verification_sandbox = apply_patch_file_system_sandbox(turn_environment, Some(&sandbox));
+    let action = codex_apply_patch::verify_apply_patch_args(args, cwd, fs.as_ref(), verification_sandbox)
         .await
         .map_err(patch_verification_error)?;
     prepare_verified_patch(action, turn_environment.clone(), step_context)
