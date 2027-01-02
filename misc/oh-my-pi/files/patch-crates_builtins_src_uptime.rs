--- crates/builtins/src/uptime.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/builtins/src/uptime.rs
@@ -483,7 +483,7 @@
 
 /// The kernel's boot time, which gnulib substitutes when the default file
 /// has no boot record.
-#[cfg(target_vendor = "apple")]
+#[cfg(any(target_vendor = "apple", target_os = "freebsd"))]
 fn system_boot_time(_host: &Host) -> Option<i64> {
 	let mut mib = [libc::CTL_KERN, libc::KERN_BOOTTIME];
 	// SAFETY: an all-zero `timeval` is valid.
@@ -543,7 +543,7 @@
 	Some(Timestamp::now().as_second() - i64::try_from(since_boot).ok()?)
 }
 
-#[cfg(not(any(target_vendor = "apple", target_os = "linux", windows)))]
+#[cfg(not(any(target_vendor = "apple", target_os = "freebsd", target_os = "linux", windows)))]
 fn system_boot_time(_host: &Host) -> Option<i64> {
 	None
 }
