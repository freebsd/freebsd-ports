--- crates/extension_host/src/wasm_host/wit/since_v0_8_0.rs.orig	2026-12-16 15:10:32 UTC
+++ crates/extension_host/src/wasm_host/wit/since_v0_8_0.rs
@@ -1151,7 +1151,7 @@ impl platform::Host for WasmState {
         Ok((
             match env::consts::OS {
                 "macos" => platform::Os::Mac,
-                "linux" => platform::Os::Linux,
+                "linux" | "freebsd" => platform::Os::Linux,
                 "windows" => platform::Os::Windows,
                 _ => return Err(wasmtime::Error::msg("unsupported os")),
             },
