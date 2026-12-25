--- tests/unit/serve_test.ts	2026-12-09 19:44:20 UTC
+++ tests/unit/serve_test.ts
@@ -5193,6 +5193,7 @@ Deno.test(
     const { promise, resolve } = Promise.withResolvers<void>();
     let count = 0;
     await using server = Deno.serve({
+      port: 0,
       async onListen({ port }: { port: number }) {
         const res1 = await fetch(`http://localhost:${port}/`);
         assertEquals(await res1.text(), "hello world 1");
@@ -5223,6 +5224,7 @@ Deno.test(
     const { promise, resolve } = Promise.withResolvers<number>();
 
     await using server = Deno.serve({
+      port: 0,
       handler: async (req) => {
         const cloned = req.clone();
         assertEquals(req.headers, cloned.headers);
@@ -5277,6 +5279,7 @@ Deno.test(
     const { promise, resolve } = Promise.withResolvers<number>();
 
     await using server = Deno.serve({
+      port: 0,
       handler: async (req) => {
         await req.text();
 
@@ -5328,6 +5331,7 @@ Deno.test({
     const { promise, resolve } = Promise.withResolvers<number>();
 
     await using server = Deno.serve({
+      port: 0,
       handler: async (req) => {
         const _reader = req.body?.getReader();
 
@@ -5377,6 +5381,7 @@ Deno.test(
     const ac = new AbortController();
     const { promise, resolve } = Promise.withResolvers<void>();
     await using server = Deno.serve({
+      port: 0,
       async onListen({ port }) {
         const res1 = await fetch(`http://localhost:${port}/`);
         assertEquals((await res1.text()).length, 40 * 50_000);
