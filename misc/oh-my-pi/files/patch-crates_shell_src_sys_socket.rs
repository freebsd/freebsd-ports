--- crates/shell/src/sys/socket.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/shell/src/sys/socket.rs
@@ -385,7 +385,7 @@
 			(&raw const ss).cast(),
 			len,
 			host.as_mut_ptr(),
-			host.len() as libc::socklen_t,
+			host.len() as _,
 			std::ptr::null_mut(),
 			0,
 			libc::NI_NAMEREQD,
