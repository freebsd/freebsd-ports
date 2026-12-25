--- tests/specs/mod.rs	2026-12-09 19:48:43 UTC
+++ tests/specs/mod.rs
@@ -531,6 +531,7 @@
       "unix" => cfg!(unix),
       "mac" => cfg!(target_os = "macos"),
       "linux" => cfg!(target_os = "linux"),
+      "freebsd" => cfg!(target_os = "freebsd"),
       "notCI" => std::env::var_os("CI").is_none(),
       "notMacIntel" => {
         cfg!(unix)
