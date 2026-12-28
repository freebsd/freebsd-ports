--- mullvad-cli/src/cmds/mod.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-cli/src/cmds/mod.rs
@@ -17,6 +17,7 @@ pub mod reset;
 pub mod relay;
 pub mod relay_constraints;
 pub mod reset;
+#[cfg(not(target_os = "freebsd"))]
 pub mod split_tunnel;
 pub mod status;
 pub mod tunnel;
