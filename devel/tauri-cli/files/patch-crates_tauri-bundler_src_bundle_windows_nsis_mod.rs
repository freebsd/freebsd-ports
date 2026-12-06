-- the %%PREFIX%%/share/nsis directory is only used when cross-compiling Windows executable
-- it is left missing on FreeBSD, but we still create a resource_path value to make it compile

--- crates/tauri-bundler/src/bundle/windows/nsis/mod.rs.orig	2026-12-06 20:39:03 UTC
+++ crates/tauri-bundler/src/bundle/windows/nsis/mod.rs
@@ -80,6 +80,8 @@ impl NsisToolchain {
       .to_path_buf();
     #[cfg(target_os = "linux")]
     let resource_path = PathBuf::from("/usr/share/nsis");
+    #[cfg(target_os = "freebsd")]
+    let resource_path = PathBuf::from("%%PREFIX%%/share/nsis");
     #[cfg(target_os = "macos")]
     let resource_path = {
       // Homebrew installs bin/makensis and share/nsis under the same prefix.
