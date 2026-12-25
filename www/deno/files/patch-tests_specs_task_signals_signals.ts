--- tests/specs/task/signals/signals.ts	2026-12-09 19:49:31 UTC
+++ tests/specs/task/signals/signals.ts
@@ -49,10 +49,12 @@ const osSpecificSignals = signals.filter((s) => {
     case "SIGEMT":
       return Deno.build.os === "darwin";
     case "SIGINFO":
+      return Deno.build.os === "freebsd";
+    // Listening for these is forbidden (see `is_forbidden` of deno_signals)
     case "SIGFPE":
     case "SIGILL":
     case "SIGSEGV":
-      return Deno.build.os === "freebsd";
+      return false;
     case "SIGPOLL":
     case "SIGPWR":
     case "SIGSTKFLT":
