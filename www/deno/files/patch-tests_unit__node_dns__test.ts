--- tests/unit_node/dns_test.ts	2026-12-09 19:48:21 UTC
+++ tests/unit_node/dns_test.ts
@@ -1,6 +1,7 @@ import dns, { getDefaultResultOrder, lookupService } f
 // Copyright 2018-2026 the Deno authors. MIT license.
 import { assert, assertEquals, assertThrows, fail } from "@std/assert";
 import dns, { getDefaultResultOrder, lookupService } from "node:dns";
+import { ipv6LoopbackAvailable } from "../unit/test_util.ts";
 import dnsPromises, {
   getDefaultResultOrder as getDefaultResultOrderPromise,
   lookup as lookupPromise,
@@ -198,7 +199,9 @@ Deno.test("[node/dns] getDefaultResultOrder reflects s
   }
 });
 
-Deno.test("[node/dns] lookup accepts string family values", async () => {
+Deno.test("[node/dns] lookup accepts string family values", {
+  ignore: !ipv6LoopbackAvailable,
+}, async () => {
   const ipv4Result = await lookupPromise("localhost", { family: "IPv4" });
   assertEquals(ipv4Result.family, 4);
 
