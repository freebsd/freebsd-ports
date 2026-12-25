--- tests/specs/permission/special/main.js	2026-12-09 19:49:49 UTC
+++ tests/specs/permission/special/main.js
@@ -3,8 +3,8 @@ const testCases = [
 
 const testCases = [
   // Allowed, safe
-  [["darwin", "linux"], null, "/dev/null"],
-  [["darwin", "linux"], null, "/etc/passwd"],
+  [["darwin", "freebsd", "linux"], null, "/dev/null"],
+  [["darwin", "freebsd", "linux"], null, "/etc/passwd"],
   [["windows"], null, "\\\\.\\nul"],
   // Allowed with --allow-read, system monitoring files
   [["linux"], null, "/proc/pressure/memory"],
