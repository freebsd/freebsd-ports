--- cargo-crates/llama-cpp-sys-2-0.1.146/build.rs.orig	2026-12-09 04:56:52 UTC
+++ cargo-crates/llama-cpp-sys-2-0.1.146/build.rs
@@ -53,7 +53,7 @@
     {
         // Handle both full android targets and short names like arm64-v8a that cargo ndk might use
         Ok((TargetOs::Android, target))
-    } else if target.contains("linux") {
+    } else if target.contains("linux") || target.contains("freebsd") {
         Ok((TargetOs::Linux, target))
     } else {
         Err(target)
@@ -1060,6 +1060,9 @@
                 }
             }
         }
+        TargetOs::Linux if target_triple.contains("freebsd") => {
+            println!("cargo:rustc-link-lib=dylib=c++");
+        }
         TargetOs::Linux => {
             println!("cargo:rustc-link-lib=dylib=stdc++");
         }
