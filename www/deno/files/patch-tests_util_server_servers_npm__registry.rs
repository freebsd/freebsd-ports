--- tests/util/server/servers/npm_registry.rs	2026-12-09 15:34:36 UTC
+++ tests/util/server/servers/npm_registry.rs
@@ -556,14 +556,18 @@ async fn ensure_esbuild_prebuilt() -> Result<(), anyho
     ("aarch64", "linux" | "macos" | "apple") => "esbuild-aarch64",
     ("x86_64", "windows") => "esbuild-x64.exe",
     ("aarch64", "windows") => "esbuild-aarch64.exe",
-    _ => return Err(anyhow::anyhow!("unsupported platform")),
+    // No prebuilt esbuild (FreeBSD): only the tests of `deno bundle` need it,
+    // the registry answers for @esbuild/* with "not found", failing just them
+    _ => return Ok(()),
   };
 
   let folder = match std::env::consts::OS {
     "linux" => "linux64",
     "windows" => "win",
     "macos" | "apple" => "mac",
-    _ => return Err(anyhow::anyhow!("unsupported platform")),
+    // No prebuilt esbuild (FreeBSD): only the tests of `deno bundle` need it,
+    // the registry answers for @esbuild/* with "not found", failing just them
+    _ => return Ok(()),
   };
   let esbuild_prebuilt = root_path()
     .join("third_party/prebuilt")
