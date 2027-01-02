--- crates/shell/src/vfs.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/shell/src/vfs.rs
@@ -646,9 +646,9 @@
 
 /// `ENOATTR`: a provider reported no attribute of that name.
 fn no_such_attribute() -> io::Error {
-	#[cfg(any(target_os = "macos", target_os = "ios"))]
+	#[cfg(any(target_os = "macos", target_os = "ios", target_os = "freebsd"))]
 	return io::Error::from_raw_os_error(libc::ENOATTR);
-	#[cfg(all(unix, not(any(target_os = "macos", target_os = "ios"))))]
+	#[cfg(all(unix, not(any(target_os = "macos", target_os = "ios", target_os = "freebsd"))))]
 	return io::Error::from_raw_os_error(libc::ENODATA);
 	#[cfg(not(unix))]
 	return io::ErrorKind::NotFound.into();
