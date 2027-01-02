--- crates/builtins/src/ps.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/builtins/src/ps.rs
@@ -292,12 +292,12 @@
 		} else {
 			crate::proc_snapshot::sanitize_process_command(argv.join(" "))
 		};
-		#[cfg(target_os = "macos")]
+		#[cfg(any(target_os = "macos", target_os = "freebsd"))]
 		let (started_at, age) = {
 			let started_at = process.started_at();
 			(started_at, started_at.and_then(|start| now.duration_since(start).ok()))
 		};
-		#[cfg(not(target_os = "macos"))]
+		#[cfg(not(any(target_os = "macos", target_os = "freebsd")))]
 		let (started_at, age) = {
 			let age = process.age();
 			(age.and_then(|age| now.checked_sub(age)), age)
@@ -1297,15 +1297,16 @@
 	value.checked_mul(1024)
 }
 
-#[cfg(target_os = "macos")]
+#[cfg(any(target_os = "macos", target_os = "freebsd"))]
 fn ps_total_memory_bytes() -> Option<u64> {
 	let mut value = 0_u64;
 	let mut size = std::mem::size_of::<u64>();
+	let name = if cfg!(target_os = "freebsd") { c"hw.physmem" } else { c"hw.memsize" };
 	// SAFETY: the output pointer names a writable u64 and `size` reports its
 	// exact capacity; hw.memsize has no input buffer.
 	let status = unsafe {
 		libc::sysctlbyname(
-			c"hw.memsize".as_ptr(),
+			name.as_ptr(),
 			(&raw mut value).cast(),
 			&raw mut size,
 			std::ptr::null_mut(),
