--- tests/util/server/https.rs.orig	2026-12-25 04:50:05 UTC
+++ tests/util/server/https.rs
@@ -37,12 +37,23 @@ pub async fn get_tcp_listener_stream(
     .await
     .expect(host_and_port)
     .inspect(|address| addresses.push(*address))
-    .map(tokio::net::TcpListener::bind)
+    .map(|address| async move {
+      (address, tokio::net::TcpListener::bind(address).await)
+    })
     .collect::<futures::stream::FuturesUnordered<_>>()
     .collect::<Vec<_>>()
     .await
     .into_iter()
-    .map(|s| s.unwrap())
+    .filter_map(|(address, s)| match s {
+      Ok(listener) => Some(listener),
+      // Hosts without IPv6 (no ::1, or no IPv6 at all): the clients that would
+      // use it fall back to IPv4.
+      Err(e) if address.ip().is_loopback() && address.is_ipv6() => {
+        eprintln!("{address}: not serving, {e}");
+        None
+      }
+      Err(e) => panic!("{address}: {e}"),
+    })
     .map(|listener| futures::stream::unfold(listener, accept))
     .collect::<Vec<_>>();
 
