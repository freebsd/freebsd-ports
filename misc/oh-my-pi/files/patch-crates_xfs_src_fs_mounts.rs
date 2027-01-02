--- crates/xfs/src/fs/mounts.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/xfs/src/fs/mounts.rs
@@ -300,12 +300,52 @@
 		.collect()
 }
 
+#[cfg(target_os = "freebsd")]
+fn read_table() -> Vec<Mount> {
+	use std::ffi::{CStr, c_long};
+
+	let field = |raw: &[libc::c_char]| {
+		// SAFETY: `getfsstat` NUL-terminates every name field.
+		unsafe { CStr::from_ptr(raw.as_ptr()) }
+			.to_string_lossy()
+			.into_owned()
+	};
+	// SAFETY: a null buffer asks for the number of mounts.
+	let count = unsafe { libc::getfsstat(std::ptr::null_mut(), 0, libc::MNT_NOWAIT) };
+	let Ok(count) = usize::try_from(count) else {
+		return Vec::new();
+	};
+	// Room for mounts that appear between the two calls.
+	let mut table: Vec<libc::statfs> = Vec::with_capacity(count + 8);
+	let bytes = c_long::try_from(table.capacity() * size_of::<libc::statfs>()).unwrap_or(c_long::MAX);
+	// SAFETY: the buffer holds `bytes` bytes of `statfs` records.
+	let filled = unsafe { libc::getfsstat(table.as_mut_ptr(), bytes, libc::MNT_NOWAIT) };
+	let Ok(filled) = usize::try_from(filled) else {
+		return Vec::new();
+	};
+	// SAFETY: `getfsstat` initialized the first `filled` records.
+	unsafe { table.set_len(filled.min(table.capacity())) };
+	table
+		.iter()
+		.map(|fs| {
+			let remote = fs.f_flags & libc::MNT_LOCAL as u64 == 0;
+			Mount {
+				point: PathBuf::from(field(&fs.f_mntonname)),
+				remote,
+				ovnfs: remote
+					.then(|| ovnfs_socket(&field(&fs.f_mntfromname)))
+					.flatten(),
+			}
+		})
+		.collect()
+}
+
 #[cfg(target_os = "linux")]
 fn read_table() -> Vec<Mount> {
 	std::fs::read_to_string("/proc/self/mountinfo").map_or_default(|table| parse_mountinfo(&table))
 }
 
-#[cfg(not(any(target_os = "macos", target_os = "linux")))]
+#[cfg(not(any(target_os = "macos", target_os = "linux", target_os = "freebsd")))]
 const fn read_table() -> Vec<Mount> {
 	Vec::new()
 }
