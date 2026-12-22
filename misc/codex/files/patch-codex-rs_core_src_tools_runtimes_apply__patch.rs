--- codex-rs/core/src/tools/runtimes/apply_patch.rs.orig	2026-12-17 21:04:26 UTC
+++ codex-rs/core/src/tools/runtimes/apply_patch.rs
@@ -4,6 +4,7 @@ use crate::session::turn_context::TurnEnvironment;
 //! selected turn environment filesystem for both local and remote turns, with
 //! sandboxing enforced by the explicit filesystem sandbox context.
 use crate::session::turn_context::TurnEnvironment;
+use crate::tools::handlers::apply_patch::apply_patch_file_system_sandbox;
 use crate::tools::sandboxing::Approvable;
 use crate::tools::sandboxing::ApprovalAction;
 use crate::tools::sandboxing::ExecApprovalRequirement;
@@ -192,6 +193,7 @@ impl ToolRuntime<ApplyPatchRequest, ApplyPatchRuntimeO
         }
         let fs = req.turn_environment.environment().get_filesystem();
         let sandbox = Self::file_system_sandbox_context_for_attempt(req, attempt);
+        let sandbox = apply_patch_file_system_sandbox(&req.turn_environment, sandbox.as_ref());
         let mut stdout = Vec::new();
         let mut stderr = Vec::new();
         let result = codex_apply_patch::apply_patch_with_options(
@@ -210,7 +212,7 @@ impl ToolRuntime<ApplyPatchRequest, ApplyPatchRuntimeO
             &mut stdout,
             &mut stderr,
             fs.as_ref(),
-            sandbox.as_ref(),
+            sandbox,
         )
         .await;
         let stdout = String::from_utf8_lossy(&stdout).into_owned();
