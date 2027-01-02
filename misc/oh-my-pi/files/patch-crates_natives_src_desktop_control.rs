--- crates/natives/src/desktop/control.rs.orig	2026-12-30 21:13:44 UTC
+++ crates/natives/src/desktop/control.rs
@@ -744,6 +744,9 @@
 type EscapeMonitor = linux::EscapeMonitor;
 #[cfg(windows)]
 type EscapeMonitor = windows::EscapeMonitor;
+/// No physical-Escape monitor exists on this platform.
+#[cfg(not(any(target_os = "macos", target_os = "linux", windows)))]
+enum EscapeMonitor {}
 
 /// The kernel owner lives on its own thread: Windows mutex release must happen
 /// on the same thread that acquired it, even when the session is disposed from
@@ -755,6 +758,8 @@
 	_escape: Option<windows::EscapeMonitor>,
 	#[cfg(target_os = "linux")]
 	_escape: Option<linux::EscapeMonitor>,
+	#[cfg(not(any(target_os = "macos", target_os = "linux", windows)))]
+	_escape: Option<EscapeMonitor>,
 	_kernel: KernelOwner,
 	running: AtomicBool,
 }
@@ -820,6 +825,8 @@
 			_escape: Some(escape),
 			#[cfg(target_os = "linux")]
 			_escape: escape,
+			#[cfg(not(any(target_os = "macos", target_os = "linux", windows)))]
+			_escape: None,
 			_kernel: kernel,
 			running: AtomicBool::new(false),
 		})
@@ -844,6 +851,11 @@
 	#[cfg(target_os = "linux")]
 	fn escape_monitor(source: &CancellationSource) -> CoreResult<Option<EscapeMonitor>> {
 		linux::EscapeMonitor::start(EmergencyStop(Arc::downgrade(&source.0)))
+	}
+
+	#[cfg(not(any(target_os = "macos", target_os = "linux", windows)))]
+	fn escape_monitor(_source: &CancellationSource) -> CoreResult<Option<EscapeMonitor>> {
+		Ok(None)
 	}
 }
 
