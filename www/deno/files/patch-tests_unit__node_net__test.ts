--- tests/unit_node/net_test.ts	2026-12-09 19:48:21 UTC
+++ tests/unit_node/net_test.ts
@@ -129,6 +129,8 @@ Deno.test("[node/net] net.connect().unref() works", as
   const server = Deno.serve({
     signal: ctl.signal,
     port: 0, // any available port will do
+    // the wildcard address cannot be connected to everywhere (FreeBSD)
+    hostname: "127.0.0.1",
     handler: () => new Response("hello"),
     onListen: async ({ port, hostname }) => {
       hostname = Deno.build.os === "windows" ? "localhost" : hostname;
