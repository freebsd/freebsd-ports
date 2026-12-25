--- tests/util/server/servers/hyper_utils.rs	2026-12-09 18:37:31 UTC
+++ tests/util/server/servers/hyper_utils.rs
@@ -46,7 +46,17 @@
 {
   let fut: Pin<Box<dyn Future<Output = Result<(), anyhow::Error>>>> =
     async move {
-      let listener = TcpListener::bind(options.addr).await?;
+      let listener = match TcpListener::bind(options.addr).await {
+        Ok(listener) => listener,
+        // Hosts without IPv6 (no ::1, or no IPv6 at all): the clients that would
+        // use it fall back to IPv4. Report ready, or the harness waits forever.
+        Err(e) if options.addr.ip().is_loopback() && options.addr.is_ipv6() => {
+          eprintln!("{}: not serving, {e}", options.addr);
+          println!("ready: {}", options.addr);
+          return Ok(());
+        }
+        Err(e) => return Err(e.into()),
+      };
       println!("ready: {}", options.addr);
       loop {
         let (stream, _) = listener.accept().await?;
