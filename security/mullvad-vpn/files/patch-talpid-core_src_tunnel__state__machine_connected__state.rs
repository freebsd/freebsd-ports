--- talpid-core/src/tunnel_state_machine/connected_state.rs.orig	2026-12-27 00:00:00 UTC
+++ talpid-core/src/tunnel_state_machine/connected_state.rs
@@ -157,6 +157,9 @@ impl ConnectedState {
     fn set_dns(&self, shared_values: &mut SharedTunnelStateValues) -> Result<(), BoxedError> {
         let dns_config: ResolvedDnsConfig = Self::resolve_dns(&self.metadata, shared_values);
 
+        #[cfg(target_os = "freebsd")]
+        self.add_dns_routes(&dns_config, shared_values);
+
         #[cfg(not(target_os = "macos"))]
         shared_values
             .dns_monitor
@@ -192,6 +195,37 @@ impl ConnectedState {
         }
 
         Ok(())
+    }
+
+    /// Programs that are excluded from the tunnel have no default route through it, but use the same
+    /// DNS servers as all other programs.
+    #[cfg(target_os = "freebsd")]
+    fn add_dns_routes(
+        &self,
+        dns_config: &ResolvedDnsConfig,
+        shared_values: &SharedTunnelStateValues,
+    ) {
+        use talpid_routing::{Node, RequiredRoute};
+
+        let routes = dns_config
+            .tunnel_config()
+            .iter()
+            .map(|server| {
+                RequiredRoute::new(
+                    (*server).into(),
+                    Node::device(self.metadata.interface.clone()),
+                )
+            })
+            .collect();
+        if let Err(error) = shared_values
+            .runtime
+            .block_on(shared_values.route_manager.add_routes(routes))
+        {
+            log::error!(
+                "{}",
+                error.display_chain_with_msg("Failed to add routes to the DNS servers")
+            );
+        }
     }
 
     fn reset_dns(shared_values: &mut SharedTunnelStateValues) {
