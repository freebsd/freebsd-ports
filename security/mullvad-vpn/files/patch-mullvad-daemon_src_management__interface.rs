--- mullvad-daemon/src/management_interface.rs.orig	2026-12-27 00:00:00 UTC
+++ mullvad-daemon/src/management_interface.rs
@@ -852,8 +852,12 @@ impl ManagementService for ManagementServiceImpl {
             self.send_command_to_daemon(DaemonCommand::SplitTunnelIsSupported(tx))?;
             Ok(self.wait_for_result(rx).await.map(Response::new)?)
         }
-        #[cfg(not(any(target_os = "linux", target_os = "windows")))]
+        #[cfg(target_os = "freebsd")]
         {
+            Ok(Response::new(talpid_routing::exclusion::is_supported()))
+        }
+        #[cfg(not(any(target_os = "linux", target_os = "windows", target_os = "freebsd")))]
+        {
             log::error!("split_tunnel_is_supported is not available on this platform");
             Ok(Response::new(false))
         }
@@ -951,7 +955,7 @@ impl ManagementService for ManagementServiceImpl {
             .map(Response::new)
     }
 
-    #[cfg(target_os = "linux")]
+    #[cfg(any(target_os = "linux", target_os = "freebsd"))]
     async fn add_split_tunnel_app(&self, _: Request<String>) -> ServiceResult<()> {
         Ok(Response::new(()))
     }
@@ -968,7 +972,7 @@ impl ManagementService for ManagementServiceImpl {
             .map_err(map_daemon_error)
             .map(Response::new)
     }
-    #[cfg(target_os = "linux")]
+    #[cfg(any(target_os = "linux", target_os = "freebsd"))]
     async fn remove_split_tunnel_app(&self, _: Request<String>) -> ServiceResult<()> {
         Ok(Response::new(()))
     }
@@ -983,7 +987,7 @@ impl ManagementService for ManagementServiceImpl {
             .map_err(map_daemon_error)
             .map(Response::new)
     }
-    #[cfg(target_os = "linux")]
+    #[cfg(any(target_os = "linux", target_os = "freebsd"))]
     async fn clear_split_tunnel_apps(&self, _: Request<()>) -> ServiceResult<()> {
         Ok(Response::new(()))
     }
@@ -999,7 +1003,7 @@ impl ManagementService for ManagementServiceImpl {
             .map_err(map_daemon_error)
             .map(Response::new)
     }
-    #[cfg(target_os = "linux")]
+    #[cfg(any(target_os = "linux", target_os = "freebsd"))]
     async fn set_split_tunnel_state(&self, _: Request<bool>) -> ServiceResult<()> {
         Ok(Response::new(()))
     }
