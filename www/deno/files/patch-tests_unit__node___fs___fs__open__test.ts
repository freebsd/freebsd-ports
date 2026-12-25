--- tests/unit_node/_fs/_fs_open_test.ts	2026-12-09 19:47:22 UTC
+++ tests/unit_node/_fs/_fs_open_test.ts
@@ -447,8 +447,8 @@ if (Deno.build.os === "linux" || Deno.build.os === "an
   } else {
     invalidFlag = 4_210_688;
   }
-} else if (Deno.build.os === "darwin") {
-  // On macOS it's a random value that is not a valid flag.
+} else if (Deno.build.os === "darwin" || Deno.build.os === "freebsd") {
+  // On macOS and FreeBSD it's a random value that is not a valid flag.
   invalidFlag = 0x7FFFFFFF;
 }
 
