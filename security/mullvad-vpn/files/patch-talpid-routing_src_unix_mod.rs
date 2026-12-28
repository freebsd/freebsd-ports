--- talpid-routing/src/unix/mod.rs.orig	2026-12-27 00:00:00 UTC
+++ talpid-routing/src/unix/mod.rs
@@ -1,7 +1,7 @@ pub use crate::{Gateway, imp::imp::DefaultRoute};
 #[cfg(target_os = "macos")]
 pub use crate::{Gateway, imp::imp::DefaultRoute};
 
-#[cfg(any(target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 use super::RequiredRoute;
 #[cfg(target_os = "linux")]
 use super::Route;
@@ -14,9 +14,9 @@ use talpid_types::android::AndroidContext;
 #[cfg(target_os = "android")]
 use talpid_types::android::AndroidContext;
 
-#[cfg(any(target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 use futures::stream::Stream;
-#[cfg(any(target_os = "linux", target_os = "macos"))]
+#[cfg(any(target_os = "linux", target_os = "macos", target_os = "freebsd"))]
 use std::collections::HashSet;
 
 #[cfg(target_os = "linux")]
@@ -28,6 +28,15 @@ pub mod imp;
 pub mod imp;
 
 #[expect(clippy::module_inception)]
+#[cfg(target_os = "freebsd")]
+#[path = "freebsd.rs"]
+mod imp;
+#[cfg(target_os = "freebsd")]
+pub use imp::DefaultRoute;
+#[cfg(target_os = "freebsd")]
+pub mod exclusion;
+
+#[expect(clippy::module_inception)]
 #[cfg(target_os = "linux")]
 #[path = "linux.rs"]
 mod imp;
@@ -39,7 +48,7 @@ use crate::Route;
 
 #[cfg(target_os = "android")]
 use crate::Route;
-#[cfg(any(target_os = "macos", target_os = "linux"))]
+#[cfg(any(target_os = "macos", target_os = "linux", target_os = "freebsd"))]
 pub use imp::Error as PlatformError;
 
 /// Errors that can be encountered whilst interacting with a [RouteManagerHandle].
@@ -69,8 +78,15 @@ impl Error {
     }
 
     /// Return whether retrying the operation that caused this error is likely to succeed.
-    #[cfg(not(target_os = "macos"))]
+    #[cfg(target_os = "freebsd")]
     pub fn is_recoverable(&self) -> bool {
+        // The default route may disappear before the offline monitor notices.
+        matches!(self, Error::PlatformError(PlatformError::Unreachable))
+    }
+
+    /// Return whether retrying the operation that caused this error is likely to succeed.
+    #[cfg(not(any(target_os = "macos", target_os = "freebsd")))]
+    pub fn is_recoverable(&self) -> bool {
         false
     }
 }
@@ -128,6 +144,20 @@ pub(crate) enum RouteManagerCommand {
     GetDefaultGateway(oneshot::Sender<(Option<Gateway>, Option<Gateway>)>),
 }
 
+/// Commands for the underlying route manager object.
+#[cfg(target_os = "freebsd")]
+#[derive(Debug)]
+pub(crate) enum RouteManagerCommand {
+    AddRoutes(
+        HashSet<RequiredRoute>,
+        oneshot::Sender<Result<(), PlatformError>>,
+    ),
+    ClearRoutes,
+    Shutdown(oneshot::Sender<()>),
+    NewDefaultRouteListener(oneshot::Sender<mpsc::UnboundedReceiver<DefaultRouteEvent>>),
+    GetDefaultRoutes(oneshot::Sender<(Option<DefaultRoute>, Option<DefaultRoute>)>),
+}
+
 /// Event that is sent when interface details may have changed for some interface.
 #[cfg(target_os = "macos")]
 pub struct InterfaceEvent {
@@ -137,7 +167,7 @@ pub struct InterfaceEvent {
 
 /// Event that is sent when a preferred non-tunnel default route is
 /// added or removed.
-#[cfg(target_os = "macos")]
+#[cfg(any(target_os = "macos", target_os = "freebsd"))]
 #[derive(Debug, Clone, Copy)]
 pub enum DefaultRouteEvent {
     /// Added or updated a non-tunnel default IPv4 route
@@ -263,7 +293,7 @@ impl RouteManagerHandle {
     }
 
     /// Listen for non-tunnel default route changes.
-    #[cfg(target_os = "macos")]
+    #[cfg(any(target_os = "macos", target_os = "freebsd"))]
     pub async fn default_route_listener(
         &self,
     ) -> Result<impl Stream<Item = DefaultRouteEvent> + use<>, Error> {
@@ -275,7 +305,7 @@ impl RouteManagerHandle {
     }
 
     /// Get current non-tunnel default routes.
-    #[cfg(target_os = "macos")]
+    #[cfg(any(target_os = "macos", target_os = "freebsd"))]
     pub async fn get_default_routes(
         &self,
     ) -> Result<(Option<DefaultRoute>, Option<DefaultRoute>), Error> {
