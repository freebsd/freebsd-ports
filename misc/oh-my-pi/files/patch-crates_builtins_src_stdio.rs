--- crates/builtins/src/stdio.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/builtins/src/stdio.rs
@@ -666,6 +666,10 @@
 		/// pipe at a time, so a gated write never blocks.
 		pub async fn write_all(&self, mut buf: &[u8]) -> io::Result<()> {
 			while !buf.is_empty() {
+				#[cfg(target_os = "freebsd")]
+				if peer_closed(self.afd.get_ref().as_fd()) {
+					return Err(io::Error::from_raw_os_error(libc::EPIPE));
+				}
 				let mut guard = self.afd.writable().await?;
 				let fd = self.afd.get_ref().as_fd();
 				if self.gated && !writable_now(fd)? {
@@ -689,6 +693,15 @@
 		}
 	}
 
+	/// Whether the other end of `fd` is gone. kqueue refuses a write filter on
+	/// such a pipe, so its readiness would never arrive.
+	#[cfg(target_os = "freebsd")]
+	fn peer_closed(fd: BorrowedFd<'_>) -> bool {
+		let mut poll = libc::pollfd { fd: fd.as_raw_fd(), events: libc::POLLOUT, revents: 0 };
+		// SAFETY: `poll` is one valid `pollfd` for the duration of the call.
+		unsafe { libc::poll(&raw mut poll, 1, 0) > 0 && poll.revents & libc::POLLHUP != 0 }
+	}
+
 	fn sys_read(fd: i32, buf: &mut [u8]) -> io::Result<usize> {
 		// SAFETY: `buf` is valid for writes of `buf.len()` bytes and `fd` is a
 		// live descriptor owned by the caller's `AsyncFd` for the call.
