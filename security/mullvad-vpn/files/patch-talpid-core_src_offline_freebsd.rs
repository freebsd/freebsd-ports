--- talpid-core/src/offline/freebsd.rs.orig	2026-12-27 00:00:00 UTC
+++ talpid-core/src/offline/freebsd.rs
@@ -0,0 +1,82 @@
+//! Offline monitor for FreeBSD. The host is considered online while a non-tunnel default route
+//! exists.
+
+use futures::{StreamExt, channel::mpsc::UnboundedSender};
+use std::sync::{Arc, Mutex};
+use talpid_routing::{DefaultRouteEvent, RouteManagerHandle};
+use talpid_types::net::Connectivity;
+
+#[derive(thiserror::Error, Debug)]
+pub enum Error {
+    #[error("Failed to initialize route monitor")]
+    StartMonitorError(#[from] talpid_routing::Error),
+}
+
+pub struct MonitorHandle {
+    state: Arc<Mutex<State>>,
+    _notify_tx: Arc<UnboundedSender<Connectivity>>,
+}
+
+#[derive(Clone, Copy, Debug, PartialEq)]
+struct State {
+    ipv4: bool,
+    ipv6: bool,
+}
+
+impl From<State> for Connectivity {
+    fn from(state: State) -> Self {
+        Connectivity::new(state.ipv4, state.ipv6)
+    }
+}
+
+impl MonitorHandle {
+    /// Return whether the host is offline
+    #[expect(clippy::unused_async)]
+    pub async fn connectivity(&self) -> Connectivity {
+        (*self.state.lock().unwrap()).into()
+    }
+}
+
+pub async fn spawn_monitor(
+    notify_tx: UnboundedSender<Connectivity>,
+    route_manager: RouteManagerHandle,
+) -> Result<MonitorHandle, Error> {
+    let notify_tx = Arc::new(notify_tx);
+
+    // Begin observing before initializing the state
+    let mut events = route_manager.default_route_listener().await?;
+    let (v4, v6) = route_manager.get_default_routes().await?;
+    let state = Arc::new(Mutex::new(State {
+        ipv4: v4.is_some(),
+        ipv6: v6.is_some(),
+    }));
+
+    let weak_state = Arc::downgrade(&state);
+    let weak_notify_tx = Arc::downgrade(&notify_tx);
+    tokio::spawn(async move {
+        while let Some(event) = events.next().await {
+            let (Some(state), Some(notify_tx)) = (weak_state.upgrade(), weak_notify_tx.upgrade())
+            else {
+                break;
+            };
+            let mut state = state.lock().unwrap();
+            let previous = *state;
+            match event {
+                DefaultRouteEvent::AddedOrChangedV4 => state.ipv4 = true,
+                DefaultRouteEvent::AddedOrChangedV6 => state.ipv6 = true,
+                DefaultRouteEvent::RemovedV4 => state.ipv4 = false,
+                DefaultRouteEvent::RemovedV6 => state.ipv6 = false,
+            }
+            if *state != previous {
+                log::info!("Connectivity changed: {:?}", *state);
+                let _ = notify_tx.unbounded_send((*state).into());
+            }
+        }
+        log::trace!("Offline monitor exiting");
+    });
+
+    Ok(MonitorHandle {
+        state,
+        _notify_tx: notify_tx,
+    })
+}
