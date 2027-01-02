--- crates/natives/src/rawproc.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/natives/src/rawproc.rs
@@ -480,6 +480,16 @@
 /// Ordered event channel into JavaScript.
 type EventSink = ThreadsafeFunction<Event, (), (), Status, false>;
 
+/// Whether the other end of `fd` is gone. kqueue refuses a write filter on
+/// such a pipe, so its readiness would never arrive.
+#[cfg(target_os = "freebsd")]
+fn peer_closed(fd: &std::os::fd::OwnedFd) -> bool {
+	use std::os::fd::AsRawFd;
+	let mut poll = libc::pollfd { fd: fd.as_raw_fd(), events: libc::POLLOUT, revents: 0 };
+	// SAFETY: `poll` is one valid `pollfd` for the duration of the call.
+	unsafe { libc::poll(&raw mut poll, 1, 0) > 0 && poll.revents & libc::POLLHUP != 0 }
+}
+
 /// Nonblocking pipe/pty end registered with the Tokio reactor.
 #[cfg(unix)]
 struct FdIo(tokio::io::unix::AsyncFd<std::os::fd::OwnedFd>);
@@ -527,6 +537,10 @@
 	async fn write(&self, buf: &[u8]) -> io::Result<usize> {
 		use std::os::fd::AsRawFd;
 		loop {
+			#[cfg(target_os = "freebsd")]
+			if peer_closed(self.0.get_ref()) {
+				return Err(io::Error::from_raw_os_error(libc::EPIPE));
+			}
 			let mut guard = self.0.writable().await?;
 			let result = guard.try_io(|fd| {
 				// SAFETY: writes from `buf`, which is valid for `buf.len()` bytes.
