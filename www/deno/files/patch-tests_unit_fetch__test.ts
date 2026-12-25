--- tests/unit/fetch_test.ts	2026-12-09 19:48:45 UTC
+++ tests/unit/fetch_test.ts
@@ -2870,7 +2870,8 @@ Deno.test(
 Deno.test(
   {
     permissions: { net: true },
-    ignore: Deno.build.os === "windows",
+    // vsock is available on Linux and macOS
+    ignore: Deno.build.os === "windows" || Deno.build.os === "freebsd",
   },
   function createHttpClientWithVsockProxy() {
     // Test that creating an HttpClient with vsock proxy succeeds
