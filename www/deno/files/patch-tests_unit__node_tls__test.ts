--- tests/unit_node/tls_test.ts	2026-12-09 19:47:22 UTC
+++ tests/unit_node/tls_test.ts
@@ -16,7 +16,7 @@ import process from "node:process";
 import { setImmediate } from "node:timers";
 import { Buffer } from "node:buffer";
 import process from "node:process";
-import { execCode } from "../unit/test_util.ts";
+import { execCode, ipv6LoopbackAvailable } from "../unit/test_util.ts";
 
 const tlsTestdataDir = fromFileUrl(
   new URL("../testdata/tls", import.meta.url),
@@ -391,7 +391,7 @@ Deno.test("tls.connect mid-read tcp->tls upgrade", asy
   const { promise, resolve } = Promise.withResolvers<void>();
   const ctl = new AbortController();
   const serve = Deno.serve({
-    port: 8443,
+    port: 0,
     key,
     cert,
     signal: ctl.signal,
@@ -401,7 +401,7 @@ Deno.test("tls.connect mid-read tcp->tls upgrade", asy
 
   const conn = tls.connect({
     host: "localhost",
-    port: 8443,
+    port: serve.addr.port,
     secureContext: {
       ca: rootCaCert,
       // deno-lint-ignore no-explicit-any
@@ -578,7 +578,9 @@ Deno.test("tls.rootCertificates is not empty", () => {
   }, TypeError);
 });
 
-Deno.test("TLSSocket.alpnProtocol is set for client", async () => {
+Deno.test("TLSSocket.alpnProtocol is set for client", {
+  ignore: !ipv6LoopbackAvailable,
+}, async () => {
   const listener = Deno.listenTls({
     hostname: "::1",
     port: 0,
