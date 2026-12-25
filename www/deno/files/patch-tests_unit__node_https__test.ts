--- tests/unit_node/https_test.ts	2026-12-09 19:48:04 UTC
+++ tests/unit_node/https_test.ts
@@ -2,7 +2,11 @@ import https from "node:https";
 
 import http from "node:http";
 import https from "node:https";
-import { assert, assertEquals } from "../unit/test_util.ts";
+import {
+  assert,
+  assertEquals,
+  ipv6LoopbackAvailable,
+} from "../unit/test_util.ts";
 import type { AddressInfo } from "node:net";
 
 Deno.test("[node/https] Server.address() includes family property", async () => {
@@ -31,7 +35,7 @@ Deno.test("[node/https] Server.address() includes fami
   }
 
   // Test IPv6
-  {
+  if (ipv6LoopbackAvailable) {
     const { promise, resolve } = Promise.withResolvers<void>();
     const server = https.createServer({
       cert: Deno.readTextFileSync(certFile),
