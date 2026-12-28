--- talpid-core/src/tunnel_state_machine/tunnel_monitor.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-core/src/tunnel_state_machine/tunnel_monitor.rs
@@ -200,7 +200,7 @@ fn is_ipv6_enabled_in_os() -> bool {
             .map(|disable_ipv6| disable_ipv6.trim() == "0")
             .unwrap_or(false)
     }
-    #[cfg(any(target_os = "macos", target_os = "android"))]
+    #[cfg(any(target_os = "macos", target_os = "android", target_os = "freebsd"))]
     {
         true
     }
