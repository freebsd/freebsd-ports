--- ext/napi/uv.rs	2026-12-09 12:24:39 UTC
+++ ext/napi/uv.rs
@@ -448,9 +448,9 @@ const UV_IDLE_SIZE: usize = 120;
 const UV_CHECK_SIZE: usize = 120;
 const UV_IDLE_SIZE: usize = 120;
 
-#[cfg(target_os = "macos")]
+#[cfg(any(target_os = "macos", target_os = "freebsd"))]
 const UV_POLL_SIZE: usize = 168;
-#[cfg(all(unix, not(target_os = "macos")))]
+#[cfg(all(unix, not(any(target_os = "macos", target_os = "freebsd"))))]
 const UV_POLL_SIZE: usize = 160;
 #[cfg(windows)]
 const UV_POLL_SIZE: usize = 416;
