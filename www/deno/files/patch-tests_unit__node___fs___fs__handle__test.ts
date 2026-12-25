--- tests/unit_node/_fs/_fs_handle_test.ts	2026-12-09 19:47:22 UTC
+++ tests/unit_node/_fs/_fs_handle_test.ts
@@ -324,8 +324,8 @@ Deno.test({
       "Operation not permitted",
     );
 
-    const realUid = Deno.uid() || 1000;
-    const realGid = Deno.gid() || 1000;
+    const realUid = Deno.uid() ?? 1000;
+    const realGid = Deno.gid() ?? 1000;
 
     await fileHandle.chown(realUid, realGid);
 
