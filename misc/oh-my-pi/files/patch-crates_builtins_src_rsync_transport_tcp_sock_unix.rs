--- crates/builtins/src/rsync/transport/tcp/sock_unix.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/builtins/src/rsync/transport/tcp/sock_unix.rs
@@ -139,7 +139,7 @@
 			addr.as_ptr(),
 			addr.len,
 			buf.as_mut_ptr(),
-			buf.len() as libc::socklen_t,
+			buf.len() as _,
 			std::ptr::null_mut(),
 			0,
 			libc::NI_NUMERICHOST,
