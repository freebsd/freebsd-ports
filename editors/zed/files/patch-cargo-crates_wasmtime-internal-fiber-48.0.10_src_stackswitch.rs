--- cargo-crates/wasmtime-internal-fiber-48.0.10/src/stackswitch.rs.orig	2006-07-24 01:21:28 UTC
+++ cargo-crates/wasmtime-internal-fiber-48.0.10/src/stackswitch.rs
@@ -45,6 +45,11 @@ cfg_select! {
         pub(crate) use supported::*;
         pub(crate) use loongarch64::*;
     }
+    all(target_arch = "powerpc64", target_abi = "elfv2") => {
+        mod powerpc64;
+        pub(crate) use supported::*;
+        pub(crate) use powerpc64::*;
+    }
     feature = "custom" => {
         mod custom;
         pub(crate) use supported::*;
