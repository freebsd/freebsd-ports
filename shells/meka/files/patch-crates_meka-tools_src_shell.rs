-- Use /bin/sh -c for command execution on FreeBSD because the Linux
-- sandboxing path relies on Bubblewrap, which is unavailable on FreeBSD.
-- upstreamed: https://github.com/k4yt3x/meka/pull/9

--- crates/meka-tools/src/shell.rs.orig	2026-12-07 20:30:54 UTC
+++ crates/meka-tools/src/shell.rs
@@ -662,6 +662,13 @@ impl ExecuteCommandTool {
             _ => None,
         };
 
+        #[cfg(target_os = "freebsd")]
+        let mut command_builder = {
+            let mut cmd = tokio::process::Command::new("sh");
+            cmd.arg("-c").arg(&command);
+            cmd
+        };
+
         #[cfg(target_os = "linux")]
         let mut command_builder = if sandboxed
             && let meka_base::sandbox::SandboxCapability::Bubblewrap { bwrap_path, .. } =
