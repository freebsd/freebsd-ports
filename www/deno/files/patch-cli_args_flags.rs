--- cli/args/flags.rs	2026-12-07 15:28:39 UTC
+++ cli/args/flags.rs
@@ -137,6 +137,14 @@ pub fn npm_system_info(subcommand: &DenoSubcommand) ->
           os: "linux".into(),
           cpu: "x64".into(),
         },
+        "x86_64-unknown-freebsd" => NpmSystemInfo {
+          os: "freebsd".into(),
+          cpu: "x64".into(),
+        },
+        "aarch64-unknown-freebsd" => NpmSystemInfo {
+          os: "freebsd".into(),
+          cpu: "arm64".into(),
+        },
         "x86_64-pc-windows-msvc" => NpmSystemInfo {
           os: "win32".into(),
           cpu: "x64".into(),
