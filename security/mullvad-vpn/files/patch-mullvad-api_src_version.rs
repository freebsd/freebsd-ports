--- mullvad-api/src/version.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-api/src/version.rs
@@ -114,8 +114,9 @@ impl AppVersionProxy {
             let params = VersionParameters {
                 architecture,
                 rollout,
-                // NOTE: On Linux, version metadata contains no installers
-                allow_empty: cfg!(target_os = "linux"),
+                // NOTE: On Linux, version metadata contains no installers, and it is used on
+                // FreeBSD as well
+                allow_empty: cfg!(any(target_os = "linux", target_os = "freebsd")),
                 lowest_metadata_version,
             };
 
