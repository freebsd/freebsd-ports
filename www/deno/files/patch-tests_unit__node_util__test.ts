--- tests/unit_node/util_test.ts	2026-12-09 19:47:22 UTC
+++ tests/unit_node/util_test.ts
@@ -400,7 +400,7 @@ Deno.test("[util] getSystemErrorMap()", () => {
   }
   // Smoke-check a couple of well-known platform-independent codes.
   const eaddrinuse = Deno.build.os === "windows" ? -4091 : -98;
-  if (Deno.build.os === "darwin") {
+  if (Deno.build.os === "darwin" || Deno.build.os === "freebsd") {
     assertStrictEquals(map.get(-48)?.[0], "EADDRINUSE");
   } else {
     assertStrictEquals(map.get(eaddrinuse)?.[0], "EADDRINUSE");
