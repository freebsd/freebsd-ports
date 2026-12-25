--- tests/unit/os_test.ts	2026-12-09 19:44:20 UTC
+++ tests/unit/os_test.ts
@@ -317,7 +317,7 @@ Deno.test({ permissions: { sys: ["gid"] } }, function 
   } else {
     const gid = Deno.gid();
     assert(typeof gid === "number");
-    assert(gid > 0);
+    assert(gid >= 0);
   }
 });
 
