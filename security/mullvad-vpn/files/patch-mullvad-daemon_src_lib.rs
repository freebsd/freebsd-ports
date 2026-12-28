--- mullvad-daemon/src/lib.rs.orig	2026-11-13 13:58:07 UTC
+++ mullvad-daemon/src/lib.rs
@@ -97,9 +97,10 @@ use talpid_core::tunnel_state_machine::LockdownMode;
 use talpid_core::connectivity_listener::ConnectivityListener;
 #[cfg(not(target_os = "android"))]
 use talpid_core::tunnel_state_machine::LockdownMode;
+#[cfg(not(target_os = "freebsd"))]
+use talpid_core::split_tunnel;
 use talpid_core::{
     mpsc::Sender,
-    split_tunnel,
     tunnel_state_machine::{self, TunnelCommand, TunnelStateMachineHandle},
 };
 use talpid_routing::RouteManagerHandle;
