--- tests/unit_node/process_test.ts.orig	2026-12-22 11:51:15 UTC
+++ tests/unit_node/process_test.ts
@@ -688,16 +688,16 @@ Deno.test({
     const expected = ["65536", "foo", "bar", "null", "end"];
     const scriptPath = "./testdata/process_stdin.ts";
 
-    const listener = Deno.listen({ hostname: "127.0.0.1", port: 9000 });
+    const listener = Deno.listen({ hostname: "127.0.0.1", port: 0 });
     listener.accept().then(async (conn) => {
       await conn.write(new TextEncoder().encode("foo\nbar"));
       conn.close();
       listener.close();
     });
 
-    const shell = "/bin/bash";
+    const shell = "%%LOCALBASE%%/bin/bash";
     const cmd =
-      `"${Deno.execPath()}" run ${scriptPath} < /dev/tcp/127.0.0.1/9000`;
+      `"${Deno.execPath()}" run ${scriptPath} < /dev/tcp/127.0.0.1/${(listener.addr as Deno.NetAddr).port}`;
     const args = ["-c", cmd];
 
     const p = new Deno.Command(shell, {
