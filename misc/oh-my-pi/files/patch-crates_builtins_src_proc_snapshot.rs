--- crates/builtins/src/proc_snapshot.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/builtins/src/proc_snapshot.rs
@@ -154,7 +154,7 @@
 }
 
 /// The value of the first `name=value` among `vars`; `None` when none sets `name`.
-#[cfg(any(target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 fn env_var_value<'a>(mut vars: impl Iterator<Item = &'a [u8]>, name: &[u8]) -> Option<&'a [u8]> {
 	vars.find_map(|var| var.strip_prefix(name)?.strip_prefix(b"="))
 }
@@ -1330,6 +1330,481 @@
 				delta.abs_diff(usage_delta) < Duration::from_millis(40).max(usage_delta / 4),
 				"process CPU time {delta:?} differs from getrusage {usage_delta:?}"
 			);
+		}
+	}
+}
+
+#[cfg(target_os = "freebsd")]
+pub mod sys {
+	use std::{io, path::PathBuf, ptr};
+
+	/// The `kinfo_proc` fields the snapshots read, without its raw pointers.
+	#[derive(Clone, Debug)]
+	pub struct Record {
+		pub pid:         i32,
+		pub ppid:        i32,
+		pub pgid:        i32,
+		pub sid:         i32,
+		pub tpgid:       i32,
+		pub tdev:        u64,
+		pub uid:         u32,
+		pub ruid:        u32,
+		pub gid:         u32,
+		pub rgid:        u32,
+		/// `SIDL` to `SLOCK` (`<sys/proc.h>`).
+		pub stat:        u8,
+		pub nice:        i32,
+		pub flag:        u64,
+		pub tdflags:     u64,
+		/// Seconds since the process last ran.
+		pub slept:       u32,
+		pub pri_class:   u8,
+		pub pri_level:   u8,
+		pub threads:     u32,
+		pub size:        u64,
+		pub rss_pages:   u64,
+		pub minflt:      u64,
+		pub majflt:      u64,
+		pub utime:       libc::timeval,
+		pub stime:       libc::timeval,
+		/// Decayed CPU share, scaled by `FSCALE`.
+		pub pctcpu:      u32,
+		/// Start time in microseconds since the epoch; with the pid it
+		/// identifies a process across pid reuse.
+		pub start:       u64,
+		pub comm:        String,
+		pub wmesg:       String,
+		pub ignores_hup: bool,
+	}
+
+	impl Record {
+		pub const fn is_zombie(&self) -> bool {
+			self.stat == libc::SZOMB as u8
+		}
+
+		fn new(info: &libc::kinfo_proc) -> Self {
+			let micros = (info.ki_start.tv_sec as u64)
+				.saturating_mul(1_000_000)
+				.saturating_add(info.ki_start.tv_usec as u64);
+			Self {
+				pid: info.ki_pid,
+				ppid: info.ki_ppid,
+				pgid: info.ki_pgid,
+				sid: info.ki_sid,
+				tpgid: info.ki_tpgid,
+				tdev: info.ki_tdev,
+				uid: info.ki_uid,
+				ruid: info.ki_ruid,
+				gid: info.ki_groups[0],
+				rgid: info.ki_rgid,
+				stat: info.ki_stat as u8,
+				nice: i32::from(info.ki_nice),
+				flag: info.ki_flag as u64,
+				tdflags: info.ki_tdflags as u64,
+				slept: info.ki_slptime,
+				pri_class: info.ki_pri.pri_class,
+				pri_level: info.ki_pri.pri_level,
+				threads: info.ki_numthreads as u32,
+				size: info.ki_size as u64,
+				rss_pages: info.ki_rssize as u64,
+				minflt: info.ki_rusage.ru_minflt as u64,
+				majflt: info.ki_rusage.ru_majflt as u64,
+				utime: info.ki_rusage.ru_utime,
+				stime: info.ki_rusage.ru_stime,
+				pctcpu: info.ki_pctcpu,
+				start: micros,
+				comm: text(&info.ki_comm),
+				wmesg: text(&info.ki_wmesg),
+				// SAFETY: the set is an initialized copy of the kernel's record.
+				ignores_hup: unsafe { libc::sigismember(&raw const info.ki_sigignore, libc::SIGHUP) }
+					== 1,
+			}
+		}
+	}
+
+	fn text(raw: &[libc::c_char]) -> String {
+		let bytes: Vec<u8> = raw
+			.iter()
+			.take_while(|&&byte| byte != 0)
+			.map(|&byte| byte as u8)
+			.collect();
+		String::from_utf8_lossy(&bytes).into_owned()
+	}
+
+	/// The value of a `CTL_KERN` node that may grow between two calls.
+	fn sysctl_bytes(mib: &[libc::c_int], mut capacity: usize) -> io::Result<Vec<u8>> {
+		const LIMIT: usize = 64 << 20;
+		loop {
+			let mut buffer = vec![0u8; capacity];
+			let mut size = capacity;
+			// SAFETY: buffer is writable for `size` bytes; nothing is written to
+			// the kernel.
+			let status = unsafe {
+				libc::sysctl(
+					mib.as_ptr(),
+					mib.len() as libc::c_uint,
+					buffer.as_mut_ptr().cast(),
+					&raw mut size,
+					ptr::null(),
+					0,
+				)
+			};
+			if status != 0 {
+				let err = io::Error::last_os_error();
+				if err.raw_os_error() != Some(libc::ENOMEM) || capacity >= LIMIT {
+					return Err(err);
+				}
+			} else if size < capacity || capacity >= LIMIT {
+				buffer.truncate(size);
+				return Ok(buffer);
+			}
+			capacity *= 2;
+		}
+	}
+
+	fn kinfo(flavor: libc::c_int, arg: libc::c_int) -> io::Result<Vec<Record>> {
+		const SIZE: usize = size_of::<libc::kinfo_proc>();
+		let mib = [libc::CTL_KERN, libc::KERN_PROC, flavor, arg];
+		let whole_table = flavor & !libc::KERN_PROC_INC_THREAD == libc::KERN_PROC_PROC;
+		let buffer = sysctl_bytes(&mib, SIZE * if whole_table { 512 } else { 8 })?;
+		Ok(buffer
+			.chunks_exact(SIZE)
+			.map(|chunk| {
+				// SAFETY: the kernel filled the chunk with one whole record, and
+				// the read does not rely on its alignment.
+				unsafe { ptr::read_unaligned(chunk.as_ptr().cast::<libc::kinfo_proc>()) }
+			})
+			.filter(|info| info.ki_structsize as usize == SIZE)
+			.map(|info| Record::new(&info))
+			.collect())
+	}
+
+	/// Every process, zombies included.
+	pub fn records() -> io::Result<Vec<Record>> {
+		let mut records = kinfo(libc::KERN_PROC_PROC, 0)?;
+		records.retain(|record| record.pid > 0);
+		Ok(records)
+	}
+
+	/// The process `pid`, a zombie included.
+	pub fn record(pid: i32) -> Option<Record> {
+		if pid <= 0 {
+			return None;
+		}
+		kinfo(libc::KERN_PROC_PID, pid)
+			.ok()?
+			.into_iter()
+			.find(|record| record.pid == pid)
+	}
+
+	/// One record per thread of `pid`.
+	pub fn thread_records(pid: i32) -> Vec<Record> {
+		kinfo(libc::KERN_PROC_PID | libc::KERN_PROC_INC_THREAD, pid).unwrap_or_default()
+	}
+
+	fn strings(flavor: libc::c_int, pid: i32) -> Option<Vec<u8>> {
+		if pid <= 0 {
+			return None;
+		}
+		sysctl_bytes(&[libc::CTL_KERN, libc::KERN_PROC, flavor, pid], 8192).ok()
+	}
+
+	/// The argument vector of `pid`; empty when unreadable.
+	pub fn args(pid: i32) -> Vec<String> {
+		let Some(mut buffer) = strings(libc::KERN_PROC_ARGS, pid) else {
+			return Vec::new();
+		};
+		if buffer.last() == Some(&0) {
+			buffer.pop();
+		}
+		if buffer.is_empty() {
+			return Vec::new();
+		}
+		buffer
+			.split(|byte| *byte == 0)
+			.map(|arg| String::from_utf8_lossy(arg).into_owned())
+			.collect()
+	}
+
+	/// The value of `name` in the environment of `pid`; `None` when unset or
+	/// unreadable (another user's process, a zombie).
+	pub fn env_value(pid: i32, name: &[u8]) -> Option<Vec<u8>> {
+		let environ = strings(libc::KERN_PROC_ENV, pid)?;
+		super::env_var_value(environ.split(|byte| *byte == 0), name).map(<[u8]>::to_vec)
+	}
+
+	/// The executable of `pid`; `None` when the kernel no longer knows its path.
+	pub fn executable_path(pid: i32) -> Option<Vec<u8>> {
+		let mut path = strings(libc::KERN_PROC_PATHNAME, pid)?;
+		path.truncate(path.iter().position(|byte| *byte == 0).unwrap_or(path.len()));
+		(!path.is_empty()).then_some(path)
+	}
+
+	/// Whether `pid` ignores `SIGHUP`, as `nohup` leaves it; `None` when the
+	/// process is gone.
+	pub fn ignores_hangup(pid: i32) -> Option<bool> {
+		Some(record(pid)?.ignores_hup)
+	}
+
+	/// The regular file descriptor `fd` of `pid` is open on, by path; `None`
+	/// when it is not a regular file, was deleted, or is unreadable.
+	pub fn output_file(pid: i32, fd: i32) -> Option<PathBuf> {
+		use std::{
+			ffi::OsStr,
+			mem::offset_of,
+			os::unix::ffi::OsStrExt,
+		};
+
+		const PATH: usize = offset_of!(libc::kinfo_file, kf_path);
+		let int = |record: &[u8], at: usize| {
+			Some(libc::c_int::from_ne_bytes(record.get(at..at + 4)?.try_into().ok()?))
+		};
+		let mib = [libc::CTL_KERN, libc::KERN_PROC, libc::KERN_PROC_FILEDESC, pid];
+		let buffer = sysctl_bytes(&mib, 64 << 10).ok()?;
+		// The records are packed: each is cut short after its path.
+		let mut rest = buffer.as_slice();
+		while let Some(size) = int(rest, offset_of!(libc::kinfo_file, kf_structsize)) {
+			let size = usize::try_from(size).ok().filter(|size| *size > PATH)?;
+			let record = rest.get(..size)?;
+			rest = &rest[size..];
+			if int(record, offset_of!(libc::kinfo_file, kf_fd)) != Some(fd) {
+				continue;
+			}
+			if int(record, offset_of!(libc::kinfo_file, kf_type)) != Some(libc::KF_TYPE_VNODE) {
+				return None;
+			}
+			let path = record[PATH..].split(|byte| *byte == 0).next()?;
+			let path = PathBuf::from(OsStr::from_bytes(path));
+			return (path.is_absolute() && path.metadata().is_ok_and(|meta| meta.is_file()))
+				.then_some(path);
+		}
+		None
+	}
+}
+
+#[cfg(target_os = "freebsd")]
+mod proc_snapshot {
+	use std::{
+		collections::HashMap,
+		path::Path,
+		time::{Duration, SystemTime, UNIX_EPOCH},
+	};
+
+	use super::{CpuTimes, ProcessStatus, ThreadInfo, sys};
+
+	#[derive(Clone)]
+	pub struct ProcInfo {
+		record: sys::Record,
+		args:   Vec<String>,
+	}
+
+	#[allow(
+		clippy::unnecessary_wraps,
+		reason = "Option returns match the cross-platform ProcInfo contract"
+	)]
+	impl ProcInfo {
+		pub fn all() -> Vec<Self> {
+			sys::records()
+				.unwrap_or_default()
+				.into_iter()
+				.map(|record| Self { args: sys::args(record.pid), record })
+				.collect()
+		}
+
+		fn live_record(&self) -> Option<sys::Record> {
+			sys::record(self.record.pid).filter(|now| now.start == self.record.start)
+		}
+
+		pub const fn pid(&self) -> i32 {
+			self.record.pid
+		}
+
+		pub const fn ppid(&self) -> Option<i32> {
+			Some(self.record.ppid)
+		}
+
+		pub fn args(&self) -> Vec<String> {
+			self.args.clone()
+		}
+
+		pub const fn group_id(&self) -> Option<i32> {
+			Some(self.record.pgid)
+		}
+
+		pub const fn session_id(&self) -> Option<i32> {
+			Some(self.record.sid)
+		}
+
+		pub const fn real_user_id(&self) -> Option<u32> {
+			Some(self.record.ruid)
+		}
+
+		pub const fn effective_user_id(&self) -> Option<u32> {
+			Some(self.record.uid)
+		}
+
+		pub const fn real_group_id(&self) -> Option<u32> {
+			Some(self.record.rgid)
+		}
+
+		pub const fn effective_group_id(&self) -> Option<u32> {
+			Some(self.record.gid)
+		}
+
+		pub fn terminal_id(&self) -> Option<u64> {
+			(self.record.tdev != u64::MAX).then_some(self.record.tdev)
+		}
+
+		pub fn terminal_group_id(&self) -> Option<i32> {
+			(self.record.tpgid > 0).then_some(self.record.tpgid)
+		}
+
+		pub fn priority(&self) -> Option<i32> {
+			Some(i32::from(self.record.pri_level))
+		}
+
+		pub const fn flags(&self) -> Option<u64> {
+			Some(self.record.flag)
+		}
+
+		pub const fn minor_faults(&self) -> Option<u64> {
+			Some(self.record.minflt)
+		}
+
+		pub const fn major_faults(&self) -> Option<u64> {
+			Some(self.record.majflt)
+		}
+
+		pub fn wchan(&self) -> Option<String> {
+			(!self.record.wmesg.is_empty()).then(|| self.record.wmesg.clone())
+		}
+
+		pub fn state(&self) -> char {
+			state_letter(&self.record)
+		}
+
+		/// Whether this is an exited process its parent has not reaped yet, read
+		/// from the snapshot alone.
+		pub const fn is_zombie(&self) -> bool {
+			self.record.is_zombie()
+		}
+
+		pub const fn start_time(&self) -> u64 {
+			self.record.start
+		}
+
+		pub fn started_at(&self) -> Option<SystemTime> {
+			UNIX_EPOCH.checked_add(Duration::from_micros(self.record.start))
+		}
+
+		pub fn age(&self) -> Option<Duration> {
+			SystemTime::now().duration_since(self.started_at()?).ok()
+		}
+
+		pub fn match_name(&self) -> String {
+			// The kernel cuts ki_comm to 19 bytes.
+			self
+				.args
+				.first()
+				.and_then(|arg| Path::new(arg).file_name())
+				.map(|name| name.to_string_lossy().into_owned())
+				.filter(|name| name.len() > 19 && name.starts_with(&self.record.comm))
+				.unwrap_or_else(|| self.command_name())
+		}
+
+		pub fn command_name(&self) -> String {
+			self.record.comm.clone()
+		}
+
+		pub fn status(&self) -> ProcessStatus {
+			match self.live_record() {
+				Some(record) if !record.is_zombie() => ProcessStatus::Running,
+				_ => ProcessStatus::Exited,
+			}
+		}
+
+		pub fn signal(&self, signal: i32, _queue: Option<i32>) -> bool {
+			if self.live_record().is_none() {
+				return false;
+			}
+			// SAFETY: identity was rechecked immediately before the scalar kill call.
+			unsafe { libc::kill(self.pid(), signal) == 0 }
+		}
+
+		pub fn cpu_times(&self) -> Option<CpuTimes> {
+			Some(CpuTimes {
+				user:   duration(self.record.utime),
+				system: duration(self.record.stime),
+			})
+		}
+
+		pub fn resident_bytes(&self) -> Option<u64> {
+			// SAFETY: sysconf reads a process-global constant.
+			let page = u64::try_from(unsafe { libc::sysconf(libc::_SC_PAGESIZE) }).ok()?;
+			Some(self.record.rss_pages.saturating_mul(page))
+		}
+
+		pub const fn virtual_bytes(&self) -> Option<u64> {
+			Some(self.record.size)
+		}
+
+		pub const fn thread_count(&self) -> Option<u32> {
+			Some(self.record.threads)
+		}
+
+		pub const fn nice(&self) -> Option<i32> {
+			Some(self.record.nice)
+		}
+	}
+
+	fn duration(time: libc::timeval) -> Duration {
+		Duration::from_secs(time.tv_sec as u64) + Duration::from_micros(time.tv_usec as u64)
+	}
+
+	/// The first letter of FreeBSD `ps`'s STAT column.
+	fn state_letter(record: &sys::Record) -> char {
+		match record.stat as libc::c_char {
+			libc::SIDL | libc::SRUN => 'R',
+			libc::SSLEEP if record.tdflags & libc::TDF_SINTR as u64 == 0 => 'D',
+			libc::SSLEEP if record.slept > 20 => 'I',
+			libc::SSLEEP => 'S',
+			libc::SSTOP => 'T',
+			libc::SZOMB => 'Z',
+			libc::SWAIT => 'W',
+			libc::SLOCK => 'L',
+			_ => '?',
+		}
+	}
+
+	/// Lists every thread of each process.
+	pub fn threads_by_pid(processes: &[ProcInfo]) -> HashMap<i32, Vec<ThreadInfo>> {
+		processes
+			.iter()
+			.map(|process| {
+				let threads = sys::thread_records(process.pid());
+				(process.pid(), threads.iter().map(thread_info).collect())
+			})
+			.collect()
+	}
+
+	fn thread_info(record: &sys::Record) -> ThreadInfo {
+		const FSCALE: f64 = 2048.0;
+		// <sys/priority.h>
+		const PRI_REALTIME: u8 = 2;
+		const PRI_TIMESHARE: u8 = 3;
+		const PRI_FIFO: u8 = 10;
+		ThreadInfo {
+			state:       state_letter(record),
+			priority:    Some(i32::from(record.pri_level)),
+			policy:      match record.pri_class {
+				PRI_TIMESHARE => Some('T'),
+				PRI_REALTIME => Some('R'),
+				PRI_FIFO => Some('F'),
+				_ => None,
+			},
+			user_time:   Some(duration(record.utime)),
+			system_time: Some(duration(record.stime)),
+			cpu_percent: Some(f64::from(record.pctcpu) * 100.0 / FSCALE),
 		}
 	}
 }
@@ -2109,7 +2584,7 @@
 	}
 }
 
-#[cfg(any(target_os = "linux", target_os = "macos", target_os = "windows"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd", target_os = "windows"))]
 pub use proc_snapshot::{ProcInfo, threads_by_pid};
 
 /// The processes a signal must never reach: this one and its ancestors.
@@ -2133,7 +2608,7 @@
 ///
 /// Listing is unaffected: `pgrep` still reports ancestors and `ps` still shows
 /// them. Only signalling consults this.
-#[cfg(any(target_os = "linux", target_os = "macos", target_os = "windows"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd", target_os = "windows"))]
 pub struct HostProcesses {
 	/// This process and its ancestors, nearest first.
 	pub pids:  smallvec::SmallVec<[i32; 16]>,
@@ -2146,7 +2621,7 @@
 /// Keeping the walk over this rather than over [`ProcInfo`] lets the recycling
 /// cases — which are otherwise only reachable by winning a race against the OS —
 /// be tested with a synthetic tree.
-#[cfg(any(target_os = "linux", target_os = "macos", target_os = "windows"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd", target_os = "windows"))]
 #[derive(Clone, Copy)]
 struct ChainNode {
 	ppid:  Option<i32>,
@@ -2156,7 +2631,7 @@
 	start: u64,
 }
 
-#[cfg(any(target_os = "linux", target_os = "macos", target_os = "windows"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd", target_os = "windows"))]
 impl HostProcesses {
 	/// Whether signalling `target` would reach this process or one of its
 	/// ancestors.
@@ -2242,7 +2717,7 @@
 	}
 }
 
-#[cfg(all(test, any(target_os = "linux", target_os = "macos", target_os = "windows")))]
+#[cfg(all(test, any(target_os = "linux", target_os = "macos", target_os = "freebsd", target_os = "windows")))]
 mod tests {
 	use super::{HostProcesses, ProcInfo};
 
