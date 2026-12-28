--- talpid-time/src/unix.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-time/src/unix.rs
@@ -6,7 +6,8 @@ const NSEC_PER_SEC: c_long = 1_000_000_000;
 
 const NSEC_PER_SEC: c_long = 1_000_000_000;
 
-#[cfg(any(target_os = "macos", target_os = "ios"))]
+// NOTE: On FreeBSD, `CLOCK_MONOTONIC` includes the time that the system is suspended.
+#[cfg(any(target_os = "macos", target_os = "ios", target_os = "freebsd"))]
 const CLOCK_ID: ClockId = ClockId::CLOCK_MONOTONIC;
 
 #[cfg(any(target_os = "linux", target_os = "android"))]
