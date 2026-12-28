--- mullvad-daemon/src/leak_checker/mod.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-daemon/src/leak_checker/mod.rs
@@ -152,17 +152,18 @@ impl Task {
     }
 }
 
-#[cfg(target_os = "android")]
+#[cfg(any(target_os = "android", target_os = "freebsd"))]
 #[expect(clippy::unused_async)]
 async fn check_for_leaks(
     _route_manager: &RouteManagerHandle,
     _destination: Endpoint,
 ) -> anyhow::Result<Option<LeakInfo>> {
     // TODO: We currently don't have a way to get the non-tunnel interface on Android.
+    //       FreeBSD does not support binding a socket to an interface.
     Ok(None)
 }
 
-#[cfg(not(target_os = "android"))]
+#[cfg(not(any(target_os = "android", target_os = "freebsd")))]
 async fn check_for_leaks(
     route_manager: &RouteManagerHandle,
     destination: Endpoint,
