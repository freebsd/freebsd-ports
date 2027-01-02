--- crates/shell/src/sys/tty.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/shell/src/sys/tty.rs
@@ -94,7 +94,9 @@
 	/// `IUTF8` (not in every libc target module).
 	#[cfg(target_os = "linux")]
 	const IUTF8: libc::tcflag_t = 0o040000;
-	#[cfg(not(target_os = "linux"))]
+	#[cfg(target_os = "freebsd")]
+	const IUTF8: libc::tcflag_t = 0x4000;
+	#[cfg(not(any(target_os = "linux", target_os = "freebsd")))]
 	const IUTF8: libc::tcflag_t = libc::IUTF8;
 
 	/// The platform's `c_cc` index for each [`CtlChar`] it has.
