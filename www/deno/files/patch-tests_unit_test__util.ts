--- tests/unit/test_util.ts	2026-12-09 19:48:04 UTC
+++ tests/unit/test_util.ts
@@ -1386,3 +1386,16 @@ export function unindent(strings: TemplateStringsArray
   const raw = String.raw({ raw: strings }, ...values);
   return trimIndent(raw);
 }
+
+/// Whether `::1` can be listened on: hosts without IPv6 cannot run the tests
+/// that use it.
+export const ipv6LoopbackAvailable: boolean = (() => {
+  try {
+    Deno.listen({ hostname: "::1", port: 0 }).close();
+    return true;
+  } catch (e) {
+    // Without the permission it is unknown: let the tests find out
+    return e instanceof Deno.errors.NotCapable ||
+      e instanceof Deno.errors.PermissionDenied;
+  }
+})();
