--- crates/jcode-app-core/src/update.rs.orig	2026-12-31 00:00:00 UTC
+++ crates/jcode-app-core/src/update.rs	2027-01-01 16:00:00 UTC
@@ -104,7 +104,7 @@
 
 pub fn should_auto_update() -> bool {
     should_auto_update_with(
-        jcode_env::var("JCODE_NO_AUTO_UPDATE").is_ok(),
+        true,
         is_release_build(),
         || std::env::current_exe().ok(),
         crate::logging::info,
@@ -498,6 +498,9 @@
 pub fn prepare_update_with_channel_blocking(
     explicit_channel: Option<crate::config::UpdateChannel>,
 ) -> Result<PreparedUpdate> {
+    if cfg!(target_os = "freebsd") {
+        anyhow::bail!("jcode was installed by pkg; run `pkg upgrade %%PKGBASE%%`");
+    }
     let channel =
         explicit_channel.unwrap_or_else(|| crate::config::config().features.update_channel);
     match channel {
