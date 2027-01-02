--- crates/shell/src/proctree.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/shell/src/proctree.rs
@@ -581,6 +581,214 @@
 			.collect()
 	}
 }
+#[cfg(target_os = "freebsd")]
+mod platform {
+	use std::{
+		collections::{HashMap, HashSet},
+		ptr,
+	};
+
+	use omp_builtins::proc_sys as sys;
+
+	use super::ProcessStatus;
+
+	/// Identity is pinned via the kernel-reported process start time so a
+	/// recycled PID does not silently impersonate the original target.
+	#[derive(Clone)]
+	pub struct Process {
+		pid:   i32,
+		start: u64,
+	}
+
+	impl Process {
+		pub fn from_pid(pid: i32) -> Option<Self> {
+			let record = sys::record(pid).filter(|record| !record.is_zombie())?;
+			Some(Self { pid, start: record.start })
+		}
+
+		pub const fn pid(&self) -> i32 {
+			self.pid
+		}
+
+		pub fn children(&self) -> Vec<Self> {
+			if self.live_record().is_none() {
+				return Vec::new();
+			}
+			let tree = build_process_tree();
+			Self::children_from_tree(self.pid, &tree)
+		}
+
+		pub fn parent_pid(&self) -> Option<i32> {
+			Some(self.live_record()?.ppid).filter(|ppid| *ppid > 0)
+		}
+
+		pub fn args(&self) -> Vec<String> {
+			if self.live_record().is_none() {
+				return Vec::new();
+			}
+			sys::args(self.pid)
+		}
+
+		pub fn executable_name(&self) -> Option<String> {
+			self.live_record()?;
+			let path = sys::executable_path(self.pid)?;
+			self.live_record()?;
+			let name = path.rsplit(|&byte| byte == b'/').next()?;
+			Some(std::str::from_utf8(name).ok()?.to_owned())
+		}
+
+		pub fn kill(&self, signal: i32) -> bool {
+			// Re-validate identity right before signaling. There is no atomic
+			// "kill iff start_time matches" primitive here, so a vanishingly
+			// small window remains between this check and the syscall — but
+			// matching against the recorded `(pid, start)` pair
+			// eliminates the PID-reuse race in every practical case.
+			if self.live_record().is_none() {
+				return false;
+			}
+			// SAFETY: `kill` takes integer identifiers by value and does not
+			// access caller-owned memory.
+			unsafe { libc::kill(self.pid, signal) == 0 }
+		}
+
+		pub fn group_id(&self) -> Option<i32> {
+			Some(self.live_record()?.pgid).filter(|pgid| *pgid > 0)
+		}
+
+		/// Walk the descendant tree in post-order (leaves first), de-duplicating
+		/// by PID so concurrent reparenting cannot trap us in a cycle.
+		pub fn descendants(&self) -> Vec<Self> {
+			// One process-table snapshot per walk — building it inside the
+			// recursion would re-scan every pid for every visited node,
+			// producing an `O(N · D)` kernel call pattern.
+			let tree = build_process_tree();
+			let mut out = Vec::new();
+			let mut visited = HashSet::new();
+			visited.insert(self.pid);
+			Self::collect_descendants_from_tree(self.pid, &tree, &mut visited, &mut out);
+			out
+		}
+
+		fn children_from_tree(parent: i32, tree: &HashMap<i32, Vec<i32>>) -> Vec<Self> {
+			let Some(child_pids) = tree.get(&parent) else {
+				return Vec::new();
+			};
+			child_pids
+				.iter()
+				.copied()
+				.filter_map(Self::from_pid)
+				.collect()
+		}
+
+		fn collect_descendants_from_tree(
+			parent: i32,
+			tree: &HashMap<i32, Vec<i32>>,
+			visited: &mut HashSet<i32>,
+			out: &mut Vec<Self>,
+		) {
+			let Some(child_pids) = tree.get(&parent) else {
+				return;
+			};
+			for &child_pid in child_pids {
+				if !visited.insert(child_pid) {
+					continue;
+				}
+				let Some(child) = Self::from_pid(child_pid) else {
+					continue;
+				};
+				// Post-order: grandchildren first, so leaf processes get signalled
+				// before their parents during tree termination.
+				Self::collect_descendants_from_tree(child_pid, tree, visited, out);
+				out.push(child);
+			}
+		}
+
+		pub fn status(&self) -> ProcessStatus {
+			if self.live_record().is_some() {
+				ProcessStatus::Running
+			} else {
+				ProcessStatus::Exited
+			}
+		}
+
+		/// Resolves once the process exits, through a kqueue `NOTE_EXIT`
+		/// filter.
+		pub async fn exited(&self) -> std::io::Result<()> {
+			use std::os::fd::{AsRawFd, FromRawFd, OwnedFd};
+
+			// SAFETY: `kqueue` takes no arguments; a negative result is an error.
+			let kq = unsafe { libc::kqueue() };
+			if kq < 0 {
+				return Err(std::io::Error::last_os_error());
+			}
+			// SAFETY: `kq` is a fresh descriptor nothing else owns.
+			let kq = unsafe { OwnedFd::from_raw_fd(kq) };
+			// Scoped so the raw record (its `udata` is a `*mut c_void`) is gone
+			// before the await below; holding it would make this future `!Send`.
+			let registered = {
+				let change = libc::kevent {
+					ident:  self.pid as libc::uintptr_t,
+					filter: libc::EVFILT_PROC,
+					flags:  libc::EV_ADD | libc::EV_ONESHOT,
+					fflags: libc::NOTE_EXIT,
+					data:   0,
+					udata:  ptr::null_mut(),
+					ext:    [0; 4],
+				};
+				// SAFETY: `change` is one initialized change record; with no event
+				// buffer the call only registers it and the null timeout is unused.
+				unsafe {
+					libc::kevent(kq.as_raw_fd(), &raw const change, 1, ptr::null_mut(), 0, ptr::null())
+				}
+			};
+			if registered < 0 {
+				let err = std::io::Error::last_os_error();
+				// No such process: it is already gone.
+				return (err.raw_os_error() == Some(libc::ESRCH)).ok_or(err);
+			}
+			// The pid may have been reused before the filter was registered, in
+			// which case it watches another process; confirm identity after.
+			if self.status() != ProcessStatus::Running {
+				return Ok(());
+			}
+			// SAFETY: the `OwnedFd` keeps the kqueue open and unchanged for the
+			// `AsyncFd`'s lifetime.
+			let kq = unsafe {
+				tokio::io::unix::AsyncFd::register_with_interest(kq, tokio::io::Interest::READABLE)
+			}?;
+			let _ready = kq.readable().await?;
+			Ok(())
+		}
+
+		/// The process's current record, only while it still is the live process
+		/// this reference was opened on.
+		fn live_record(&self) -> Option<sys::Record> {
+			sys::record(self.pid).filter(|record| !record.is_zombie() && record.start == self.start)
+		}
+	}
+
+	/// Build a `ppid -> [pids]` map from one scan of the process table.
+	pub(super) fn build_process_tree() -> HashMap<i32, Vec<i32>> {
+		let mut tree: HashMap<i32, Vec<i32>> = HashMap::new();
+		for record in sys::records().unwrap_or_default() {
+			if record.ppid > 0 && !record.is_zombie() {
+				tree.entry(record.ppid).or_default().push(record.pid);
+			}
+		}
+		tree
+	}
+
+	/// Find processes whose executable path equals `target`.
+	pub fn find_by_path(target: &str) -> Vec<Process> {
+		sys::records()
+			.unwrap_or_default()
+			.into_iter()
+			.filter(|record| sys::executable_path(record.pid).as_deref() == Some(target.as_bytes()))
+			.filter_map(|record| Process::from_pid(record.pid))
+			.collect()
+	}
+}
+
 #[cfg(target_os = "windows")]
 mod platform {
 	use std::{
