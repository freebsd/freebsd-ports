--- talpid-types/src/net/wireguard.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-types/src/net/wireguard.rs
@@ -55,7 +55,7 @@ impl TunnelParameters {
 
     /// Whether to use userspace WireGuard.
     pub fn use_userspace_wg(&self) -> bool {
-        cfg!(target_os = "macos")
+        cfg!(any(target_os = "macos", target_os = "freebsd"))
             || self.options.userspace
             || self.options.daita
             // Always prefer GotaTun for multihop on Windows
