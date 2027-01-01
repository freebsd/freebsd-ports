--- crates/release/src/installs.rs.orig	2026-12-30 00:00:00 UTC
+++ crates/release/src/installs.rs	2027-01-01 12:00:00 UTC
@@ -663,7 +663,7 @@
 pub fn update_answer(method: InstallMethod, executable: &Path) -> String {
     match method {
         InstallMethod::DesktopApp => crate::install::DESKTOP_APP_UPDATE_HELP.to_string(),
-        InstallMethod::System => "This copy is in a system or package directory, so it cannot update itself; update it with the package manager that installed it.".to_string(),
+        InstallMethod::System => "This copy is in a system or package directory, so it cannot update itself; run `pkg upgrade %%PKGBASE%%`.".to_string(),
         InstallMethod::ReadOnly => format!(
             "This copy is in {}, which this account cannot write, so it cannot update itself; rerun the installer into a folder you own, or update it as that folder's owner.",
             quoted(executable.parent().unwrap_or(executable))
