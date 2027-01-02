--- crates/builtins/src/rsync/matcher.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/builtins/src/rsync/matcher.rs
@@ -738,9 +738,13 @@
 
 /// The status a file shorter than its stat size leaves (upstream ENODATA).
 fn enodata() -> io::Error {
-	#[cfg(unix)]
+	#[cfg(all(unix, not(target_os = "freebsd")))]
 	{
 		io::Error::from_raw_os_error(libc::ENODATA)
+	}
+	#[cfg(target_os = "freebsd")]
+	{
+		io::Error::from_raw_os_error(libc::ENOATTR)
 	}
 	#[cfg(not(unix))]
 	{
