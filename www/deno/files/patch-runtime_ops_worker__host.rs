--- runtime/ops/worker_host.rs.orig	2026-12-22 11:51:15 UTC
+++ runtime/ops/worker_host.rs
@@ -977,12 +977,87 @@ fn get_thread_cpu_usage_by_handle(handle: u64) -> (f64
   (user_us, system_us)
 }
 
-#[cfg(not(any(target_os = "macos", target_os = "linux", windows)))]
+#[cfg(target_os = "freebsd")]
 fn capture_current_thread_handle() -> u64 {
+  let mut tid: libc::c_long = 0;
+  // SAFETY: thr_self stores the id of the calling thread.
+  unsafe { libc::thr_self(&mut tid) };
+  tid as u64
+}
+
+// The times of every thread of the process are in the kinfo_proc entries
+// that sysctl(kern.proc.pid) returns with KERN_PROC_INC_THREAD.
+#[cfg(target_os = "freebsd")]
+fn get_thread_cpu_usage_by_handle(handle: u64) -> (f64, f64) {
+  const SIZE: usize = std::mem::size_of::<libc::kinfo_proc>();
+  let mut mib = [
+    libc::CTL_KERN,
+    libc::KERN_PROC,
+    libc::KERN_PROC_PID | libc::KERN_PROC_INC_THREAD,
+    // SAFETY: getpid has no preconditions.
+    unsafe { libc::getpid() },
+  ];
+  let mut len = 0usize;
+  // SAFETY: asks for the size of the data only.
+  if unsafe {
+    libc::sysctl(
+      mib.as_mut_ptr(),
+      mib.len() as _,
+      std::ptr::null_mut(),
+      &mut len,
+      std::ptr::null(),
+      0,
+    )
+  } != 0
+  {
+    return (0.0, 0.0);
+  }
+  // threads may be created in between
+  let count = len / SIZE + 4;
+  let mut procs: Vec<libc::kinfo_proc> = Vec::with_capacity(count);
+  len = count * SIZE;
+  // SAFETY: procs has room for len bytes.
+  if unsafe {
+    libc::sysctl(
+      mib.as_mut_ptr(),
+      mib.len() as _,
+      procs.as_mut_ptr().cast(),
+      &mut len,
+      std::ptr::null(),
+      0,
+    )
+  } != 0
+  {
+    return (0.0, 0.0);
+  }
+  // SAFETY: the kernel filled len bytes of whole entries.
+  unsafe { procs.set_len(len / SIZE) };
+
+  let micros = |tv: &libc::timeval| tv.tv_sec as f64 * 1e6 + tv.tv_usec as f64;
+  procs
+    .iter()
+    .take_while(|p| p.ki_structsize as usize == SIZE)
+    .find(|p| p.ki_tid as u64 == handle)
+    .map(|p| (micros(&p.ki_rusage.ru_utime), micros(&p.ki_rusage.ru_stime)))
+    .unwrap_or((0.0, 0.0))
+}
+
+#[cfg(not(any(
+  target_os = "freebsd",
+  target_os = "macos",
+  target_os = "linux",
+  windows
+)))]
+fn capture_current_thread_handle() -> u64 {
   0
 }
 
-#[cfg(not(any(target_os = "macos", target_os = "linux", windows)))]
+#[cfg(not(any(
+  target_os = "freebsd",
+  target_os = "macos",
+  target_os = "linux",
+  windows
+)))]
 fn get_thread_cpu_usage_by_handle(_handle: u64) -> (f64, f64) {
   (0.0, 0.0)
 }
