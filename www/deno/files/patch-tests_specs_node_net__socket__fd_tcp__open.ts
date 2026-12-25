--- tests/specs/node/net_socket_fd/tcp_open.ts	2026-12-09 19:50:02 UTC
+++ tests/specs/node/net_socket_fd/tcp_open.ts
@@ -50,6 +50,8 @@ server.listen(0, "127.0.0.1", () => {
     ? "libSystem.B.dylib"
     : isWindows
     ? "ws2_32.dll"
+    : Deno.build.os === "freebsd"
+    ? "libc.so.7"
     : "libc.so.6";
 
   const lib = isWindows
@@ -85,7 +87,7 @@ server.listen(0, "127.0.0.1", () => {
   const addr = new Uint8Array(16);
   const view = new DataView(addr.buffer);
   // sin_family = AF_INET
-  if (Deno.build.os === "darwin") {
+  if (Deno.build.os === "darwin" || Deno.build.os === "freebsd") {
     addr[0] = 16; // sin_len (BSD)
     addr[1] = AF_INET; // sin_family
   } else {
