--- crates/natives/src/ps.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/natives/src/ps.rs
@@ -283,7 +283,7 @@
 
 /// Converts a kernel start time (µs since the epoch on macOS, the unit of
 /// `omp_shell::sys::proc::ProcInfo::start`) to milliseconds since the epoch.
-#[cfg(target_os = "macos")]
+#[cfg(any(target_os = "macos", target_os = "freebsd"))]
 #[allow(clippy::unnecessary_wraps, reason = "matches the Linux conversion, which can fail")]
 fn start_to_epoch_ms() -> Option<impl Fn(u64) -> f64> {
 	Some(|micros: u64| micros as f64 / 1000.0)
@@ -309,7 +309,13 @@
 }
 
 /// Start time of `pid` in milliseconds since the Unix epoch.
-#[cfg(not(any(target_os = "linux", target_os = "macos", windows)))]
+#[cfg(target_os = "freebsd")]
+fn start_time_ms(pid: i32) -> Option<f64> {
+	Some(omp_builtins::proc_sys::record(pid)?.start as f64 / 1000.0)
+}
+
+/// Start time of `pid` in milliseconds since the Unix epoch.
+#[cfg(not(any(target_os = "linux", target_os = "macos", target_os = "freebsd", windows)))]
 fn start_time_ms(_pid: i32) -> Option<f64> {
 	None
 }
@@ -381,7 +387,7 @@
 
 /// Environment-tagged process scans and family kills over the shell's
 /// process table.
-#[cfg(any(target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 mod scan {
 	use std::io;
 
@@ -432,7 +438,7 @@
 	fn command_line(p: &ProcInfo) -> String {
 		#[cfg(target_os = "linux")]
 		let args = proc_sys::cmdline(p.pid).unwrap_or_default();
-		#[cfg(target_os = "macos")]
+		#[cfg(any(target_os = "macos", target_os = "freebsd"))]
 		let args = proc_sys::args(p.pid);
 		if args.is_empty() {
 			p.name.to_string()
@@ -462,7 +468,7 @@
 
 /// No readable process environment: scans find nothing, family kills take
 /// each pid's tree.
-#[cfg(not(any(target_os = "linux", target_os = "macos")))]
+#[cfg(not(any(target_os = "linux", target_os = "macos", target_os = "freebsd")))]
 mod scan {
 	use std::io;
 
