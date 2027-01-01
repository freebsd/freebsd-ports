--- crates/jcode-app-core/src/update_preview.rs.orig	2026-12-31 00:00:00 UTC
+++ crates/jcode-app-core/src/update_preview.rs	2027-01-01 16:00:00 UTC
@@ -241,6 +241,9 @@
 pub fn check_for_update_with_channel_blocking(
     explicit_channel: Option<crate::config::UpdateChannel>,
 ) -> Result<Option<GitHubRelease>> {
+    if cfg!(target_os = "freebsd") {
+        anyhow::bail!("jcode was installed by pkg; run `pkg upgrade %%PKGBASE%%`");
+    }
     let channel =
         explicit_channel.unwrap_or_else(|| crate::config::config().features.update_channel);
     match channel {
