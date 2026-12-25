--- tests/specs/node/net_socket_fd/double_close_fd_reuse.ts	2026-12-09 19:50:02 UTC
+++ tests/specs/node/net_socket_fd/double_close_fd_reuse.ts
@@ -19,7 +19,11 @@ const { TCP, constants: TCPConstants } = require("inte
 const { TCP, constants: TCPConstants } = require("internal/test/binding")
   .internalBinding("tcp_wrap");
 
-const libName = Deno.build.os === "darwin" ? "libSystem.B.dylib" : "libc.so.6";
+const libName = Deno.build.os === "darwin"
+  ? "libSystem.B.dylib"
+  : Deno.build.os === "freebsd"
+  ? "libc.so.7"
+  : "libc.so.6";
 const lib = Deno.dlopen(libName, {
   socket: { parameters: ["i32", "i32", "i32"], result: "i32" },
   close: { parameters: ["i32"], result: "i32" },
