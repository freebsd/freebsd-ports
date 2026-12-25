--- tests/unit_node/http2_test.ts	2026-12-09 19:48:04 UTC
+++ tests/unit_node/http2_test.ts
@@ -11,7 +11,7 @@ import { assert, assertEquals, assertRejects } from "@
 import { join } from "node:path";
 import * as net from "node:net";
 import { assert, assertEquals, assertRejects } from "@std/assert";
-import { curlRequest } from "../unit/test_util.ts";
+import { curlRequest, ipv6LoopbackAvailable } from "../unit/test_util.ts";
 import { createRequire } from "node:module";
 const require = createRequire(import.meta.url);
 
@@ -558,7 +558,7 @@ Deno.test("[node/http2] Server.address() includes fami
   }
 
   // Test IPv6
-  {
+  if (ipv6LoopbackAvailable) {
     const { promise, resolve } = Promise.withResolvers<void>();
     const server = http2.createServer((_req, res) => {
       res.end("ok");
