--- tests/unit_node/http_test.ts	2026-12-09 19:48:04 UTC
+++ tests/unit_node/http_test.ts
@@ -39,7 +39,7 @@ import { setImmediate } from "node:timers";
 import { gzip } from "node:zlib";
 import { Buffer } from "node:buffer";
 import { setImmediate } from "node:timers";
-import { execCode } from "../unit/test_util.ts";
+import { execCode, ipv6LoopbackAvailable } from "../unit/test_util.ts";
 
 // Destroy idle keep-alive sockets before each test so that sequential
 // tests reusing the same port (e.g. 4505) don't fail with EADDRINUSE.
@@ -596,7 +596,9 @@ Deno.test("[node/http] request with headers", async ()
   await promise;
 });
 
-Deno.test("[node/http] request with ipv6 host", async () => {
+Deno.test("[node/http] request with ipv6 host", {
+  ignore: !ipv6LoopbackAvailable,
+}, async () => {
   const server = http.createServer((_req, res) => res.end()).listen(0, "::1");
   await once(server, "listening");
   const { port } = server.address() as AddressInfo;
@@ -1325,13 +1327,14 @@ Deno.test("[node/http] server emits error if addr in u
   const deferred2 = Promise.withResolvers<Error>();
 
   const server = http.createServer();
-  server.listen(9001);
+  server.listen(0);
+  const { port } = server.address() as AddressInfo;
 
   const server2 = http.createServer();
   server2.on("error", (e) => {
     deferred2.resolve(e);
   });
-  server2.listen(9001);
+  server2.listen(port);
 
   const err = await deferred2.promise;
   server.close(() => deferred1.resolve());
@@ -2679,7 +2682,7 @@ Deno.test("[node/http] Server.address() includes famil
   }
 
   // Test IPv6
-  {
+  if (ipv6LoopbackAvailable) {
     const { promise, resolve } = Promise.withResolvers<void>();
     const server = http.createServer((_req, res) => res.end("ok"));
 
