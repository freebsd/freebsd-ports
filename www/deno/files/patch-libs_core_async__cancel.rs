--- libs/core/async_cancel.rs	2026-12-09 12:26:58 UTC
+++ libs/core/async_cancel.rs
@@ -734,7 +734,7 @@ mod tests {
   use futures::future::TryFutureExt;
   use futures::pending;
   use futures::select;
-  use tokio::net::TcpStream;
+  use tokio::net::UdpSocket;
   use tokio::spawn;
   use tokio::task::yield_now;
 
@@ -848,11 +848,15 @@ mod tests {
     }
 
     {
-      // Cancel a network I/O future right after polling it.
+      // Cancel a network I/O future right after polling it. Use a receive,
+      // which stays pending until canceled: connecting to a closed loopback
+      // port fails at once on the BSDs, so it would never be pending.
       let cancel_handle = Rc::new(CancelHandle::new());
+      let socket = UdpSocket::bind("127.0.0.1:0").await.unwrap();
+      let mut buf = [0u8; 1];
       let result = loop {
         select! {
-          r = TcpStream::connect("127.0.0.1:12345")
+          r = socket.recv_from(&mut buf)
             .try_or_cancel(&cancel_handle) => break r,
           default => cancel_handle.cancel(),
         };
