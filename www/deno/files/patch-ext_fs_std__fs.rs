--- ext/fs/std_fs.rs	2026-12-09 19:44:09 UTC
+++ ext/fs/std_fs.rs
@@ -1290,11 +1290,32 @@ fn truncate(path: &Path, len: u64) -> FsResult<()> {
     use std::os::unix::fs::OpenOptionsExt;
     open_options.custom_flags(libc::O_NOFOLLOW);
   }
-  let file = open_options.open(path)?;
+  let file = open_options.open(path).map_err(nofollow_error_to_eloop)?;
   file.set_len(len)?;
   Ok(())
 }
 
+/// Whether the error is that of `open` with `O_NOFOLLOW` finding a symlink:
+/// `ELOOP`, except on FreeBSD, which reports it as `EMLINK`.
+#[cfg(unix)]
+fn is_nofollow_error(err: &io::Error) -> bool {
+  match err.raw_os_error() {
+    Some(libc::ELOOP) => true,
+    #[cfg(target_os = "freebsd")]
+    Some(libc::EMLINK) => true,
+    _ => false,
+  }
+}
+
+/// Reports `O_NOFOLLOW` finding a symlink as `ELOOP` on every platform.
+fn nofollow_error_to_eloop(err: io::Error) -> io::Error {
+  #[cfg(unix)]
+  if is_nofollow_error(&err) {
+    return io::Error::from_raw_os_error(libc::ELOOP);
+  }
+  err
+}
+
 fn open_options(options: OpenOptions) -> fs::OpenOptions {
   let mut open_options = fs::OpenOptions::new();
   if let Some(mode) = options.mode {
@@ -1397,7 +1418,7 @@ fn open_path_with_options(
     // See https://github.com/denoland/deno/issues/29139.
     #[cfg(unix)]
     Err(err)
-      if path.canonicalized() && err.raw_os_error() == Some(libc::ELOOP) =>
+      if path.canonicalized() && is_nofollow_error(&err) =>
     {
       Err(io::Error::from_raw_os_error(libc::ENOENT))
     }
