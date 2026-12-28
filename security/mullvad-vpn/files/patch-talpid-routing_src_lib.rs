--- talpid-routing/src/lib.rs.orig	2026-11-13 13:58:07 UTC
+++ talpid-routing/src/lib.rs
@@ -26,6 +26,9 @@ pub use imp::{
     imp::{DefaultRouteEvent, RouteError, RoutingTable, data},
 };
 
+#[cfg(target_os = "freebsd")]
+pub use imp::{DefaultRoute, DefaultRouteEvent, PlatformError};
+
 pub use imp::{Error, RouteManagerHandle};
 
 /// Link-layer/MAC address
