--- mullvad-daemon/src/version/check.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-daemon/src/version/check.rs
@@ -51,7 +51,8 @@ const IMMEDIATE_RETRY_STRATEGY: ConstantInterval = Con
 /// Retry strategy for `GetVersionInfo`.
 const IMMEDIATE_RETRY_STRATEGY: ConstantInterval = ConstantInterval::new(Duration::ZERO, Some(3));
 
-#[cfg(target_os = "linux")]
+// There are no releases for FreeBSD, but the Linux releases tell which versions are supported.
+#[cfg(any(target_os = "linux", target_os = "freebsd"))]
 const PLATFORM: &str = "linux";
 #[cfg(target_os = "macos")]
 const PLATFORM: &str = "macos";
