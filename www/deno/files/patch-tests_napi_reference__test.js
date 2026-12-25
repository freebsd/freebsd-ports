--- tests/napi/reference_test.js	2026-12-09 23:00:01 UTC
+++ tests/napi/reference_test.js
@@ -38,6 +38,7 @@ Deno.test("napi reference double delete does not crash
       const [libPrefix, libSuffix] = {
         darwin: ["lib", "dylib"],
         linux: ["lib", "so"],
+        freebsd: ["lib", "so"],
         windows: ["", "dll"],
       }[Deno.build.os];
       const module = {};
