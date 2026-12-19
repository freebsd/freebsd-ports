--- src/walk_ordered.rs.orig
+++ src/walk_ordered.rs
@@ -726,7 +726,10 @@
   }
 }
 
-#[cfg(unix)]
+// FreeBSD mounts fdescfs with only the standard descriptors, so reading a
+// directory through /dev/fd/<fd> fails with ENOENT.  Open it by name there and
+// keep the symlink check, as on the platforms without /dev/fd.
+#[cfg(all(unix, not(target_os = "freebsd")))]
 fn read_dir_without_following(directory: &str) -> io::Result<Option<fs::ReadDir>> {
   use std::os::fd::AsRawFd;
   use std::os::unix::fs::MetadataExt;
@@ -740,7 +743,7 @@
   fs::read_dir(format!("/dev/fd/{}", handle.as_raw_fd())).map(Some)
 }
 
-#[cfg(not(unix))]
+#[cfg(any(not(unix), target_os = "freebsd"))]
 fn read_dir_without_following(directory: &str) -> io::Result<Option<fs::ReadDir>> {
   match fs::symlink_metadata(directory)?.is_dir() {
     true => fs::read_dir(directory).map(Some),
