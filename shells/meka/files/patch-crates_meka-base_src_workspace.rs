-- Add FreeBSD system paths to the sandbox allow-list so meka compiles
-- on FreeBSD.  Without this, SYSTEM_READ_PATHS is undefined for target_os
-- "freebsd" and the build fails in crates/meka-base/src/workspace.rs.
-- upstreamed: https://github.com/k4yt3x/meka/pull/9

--- crates/meka-base/src/workspace.rs.orig	2026-12-07 20:32:25 UTC
+++ crates/meka-base/src/workspace.rs
@@ -1019,6 +1019,20 @@ pub const SYSTEM_READ_PATHS: &[&str] = &[
     "/Library/Developer",
     "/dev",
 ];
+#[cfg(target_os = "freebsd")]
+pub const SYSTEM_READ_PATHS: &[&str] = &[
+    "/bin",
+    "/sbin",
+    "/usr",
+    "/lib",
+    "/libexec",
+    "/etc",
+    "/dev",
+    "/proc",
+    "/var/db",
+    "/compat",
+    "/usr/local",
+];
 #[cfg(windows)]
 pub const SYSTEM_READ_PATHS: &[&str] = &[];
 
