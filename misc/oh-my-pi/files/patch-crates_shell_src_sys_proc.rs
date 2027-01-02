--- crates/shell/src/sys/proc.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/shell/src/sys/proc.rs
@@ -345,6 +345,66 @@
 			None => unsafe { libc::kill(p.pid, sig) },
 		};
 		if rc == 0 {
+			return Ok(true);
+		}
+		let e = io::Error::last_os_error();
+		if e.raw_os_error() == Some(libc::ESRCH) {
+			Ok(false)
+		} else {
+			Err(e)
+		}
+	}
+}
+
+#[cfg(target_os = "freebsd")]
+mod sys {
+	use std::io;
+
+	use bstr::BString;
+	use omp_builtins::proc_sys::{self, Record};
+
+	use super::{ProcInfo, ProcState};
+
+	pub fn list() -> io::Result<Vec<ProcInfo>> {
+		Ok(proc_sys::records()?.into_iter().map(convert).collect())
+	}
+
+	pub fn info(pid: i32) -> Option<ProcInfo> {
+		proc_sys::record(pid).map(convert)
+	}
+
+	fn convert(record: Record) -> ProcInfo {
+		let state = match record.stat as libc::c_char {
+			libc::SRUN => ProcState::Running,
+			libc::SSLEEP | libc::SLOCK => ProcState::Sleeping,
+			libc::SSTOP => ProcState::Stopped,
+			libc::SZOMB => ProcState::Zombie,
+			_ => ProcState::Other,
+		};
+		ProcInfo {
+			pid: record.pid,
+			ppid: record.ppid,
+			pgid: record.pgid,
+			sid: record.sid,
+			state,
+			name: BString::from(record.comm),
+			start: record.start,
+		}
+	}
+
+	pub fn now() -> io::Result<u64> {
+		let since = std::time::SystemTime::now()
+			.duration_since(std::time::UNIX_EPOCH)
+			.map_err(io::Error::other)?;
+		Ok(since.as_micros() as u64)
+	}
+
+	pub fn signal_pinned(p: &ProcInfo, sig: i32) -> io::Result<bool> {
+		if info(p.pid).is_none_or(|now| now.start != p.start) {
+			return Ok(false);
+		}
+		// SAFETY: plain syscall without pointer arguments.
+		if unsafe { libc::kill(p.pid, sig) } == 0 {
 			return Ok(true);
 		}
 		let e = io::Error::last_os_error();
