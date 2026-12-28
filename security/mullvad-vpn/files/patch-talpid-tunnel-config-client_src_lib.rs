--- talpid-tunnel-config-client/src/lib.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-tunnel-config-client/src/lib.rs
@@ -281,7 +281,7 @@ const fn get_platform() -> proto::DaitaPlatform {
     use proto::DaitaPlatform;
     const PLATFORM: DaitaPlatform = cfg_select! {
         target_os = "windows" => { DaitaPlatform::WindowsWgGo }
-        target_os = "linux"   => { DaitaPlatform::LinuxWgGo }
+        any(target_os = "linux", target_os = "freebsd") => { DaitaPlatform::LinuxWgGo }
         target_os = "macos"   => { DaitaPlatform::MacosWgGo }
         target_os = "android" => { DaitaPlatform::AndroidWgGo }
         target_os = "ios"     => { DaitaPlatform::IosWgGo }
