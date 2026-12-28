--- mullvad-leak-checker/src/traceroute.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-leak-checker/src/traceroute.rs
@@ -7,7 +7,7 @@ mod windows;
 mod windows;
 
 /// Traceroute implementation for unix.
-#[cfg(unix)]
+#[cfg(all(unix, not(target_os = "freebsd")))]
 mod unix;
 
 #[derive(Clone, clap::Args)]
@@ -76,7 +76,14 @@ pub async fn try_run_leak_test(opt: &TracerouteOpt) ->
 /// This test needs a raw socket to be able to listen for the ICMP responses, therefore it requires
 /// root/admin privileges.
 pub async fn try_run_leak_test(opt: &TracerouteOpt) -> anyhow::Result<LeakStatus> {
-    #[cfg(unix)]
+    // There is no way to bind a socket to an interface on FreeBSD.
+    #[cfg(target_os = "freebsd")]
+    {
+        let _ = opt;
+        anyhow::bail!("Leak tests are not supported on FreeBSD")
+    }
+
+    #[cfg(all(unix, not(target_os = "freebsd")))]
     return {
         #[cfg(target_os = "android")]
         type Impl = unix::android::TracerouteAndroid;
