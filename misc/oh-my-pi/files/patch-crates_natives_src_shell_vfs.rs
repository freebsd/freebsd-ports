--- crates/natives/src/shell/vfs.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/natives/src/shell/vfs.rs
@@ -1650,7 +1650,10 @@
 		"ELOOP" => libc::ELOOP,
 		"ENAMETOOLONG" => libc::ENAMETOOLONG,
 		"EBADF" => libc::EBADF,
+		#[cfg(not(target_os = "freebsd"))]
 		"ENODATA" => libc::ENODATA,
+		#[cfg(target_os = "freebsd")]
+		"ENODATA" => libc::ENOATTR,
 		#[cfg(any(target_os = "linux", target_os = "android"))]
 		"ENOATTR" => libc::ENODATA,
 		#[cfg(not(any(target_os = "linux", target_os = "android")))]
