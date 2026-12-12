--- cargo-crates/llama-cpp-sys-2-0.1.161/build.rs.orig	2006-07-24 01:21:28 UTC
+++ cargo-crates/llama-cpp-sys-2-0.1.161/build.rs
@@ -18,10 +18,18 @@ enum AppleVariant {
     Other,
 }
 
+enum BSDVariant {
+    FreeBSD,
+    OpenBSD,
+    NetBSD,
+    DragonFlyBSD,
+}
+
 enum TargetOs {
     Windows(WindowsVariant),
     Apple(AppleVariant),
     Linux,
+    Bsd(BSDVariant),
     Android,
     Emscripten,
 }
@@ -81,6 +89,14 @@ fn parse_target_os() -> Result<(TargetOs, String), Str
         Ok((TargetOs::Android, target))
     } else if target.contains("linux") {
         Ok((TargetOs::Linux, target))
+    } else if target.contains("freebsd") {
+        Ok((TargetOs::Bsd(BSDVariant::FreeBSD), target))
+    } else if target.contains("openbsd") {
+        Ok((TargetOs::Bsd(BSDVariant::OpenBSD), target))
+    } else if target.contains("netbsd") {
+        Ok((TargetOs::Bsd(BSDVariant::NetBSD), target))
+    } else if target.contains("dragonfly") {
+        Ok((TargetOs::Bsd(BSDVariant::DragonFlyBSD), target))
     } else if target.contains("emscripten") {
         Ok((TargetOs::Emscripten, target))
     } else {
@@ -124,7 +140,7 @@ fn lib_suffix(target_os: &TargetOs, shared: bool) -> &
                 ".a"
             }
         }
-        TargetOs::Linux | TargetOs::Android | TargetOs::Emscripten => {
+        TargetOs::Linux | TargetOs::Bsd(_) | TargetOs::Android | TargetOs::Emscripten => {
             if shared {
                 ".so"
             } else {
@@ -1006,7 +1022,7 @@ fn main() {
         config.define("LLAMA_WASM_MEM64", mem64);
     }
 
-    if matches!(target_os, TargetOs::Linux)
+    if matches!(target_os, TargetOs::Linux | TargetOs::Bsd(_))
         && target_triple.contains("aarch64")
         && target_cpu != Some("native".into())
     {
@@ -1057,7 +1073,7 @@ fn main() {
                     config.cxxflag("/FS");
                 }
             }
-            TargetOs::Linux => {
+            TargetOs::Linux | TargetOs::Bsd(_) => {
                 // If we are not using system provided vulkan SDK, add vulkan libs for linking
                 if let Ok(vulkan_path) = env::var("VULKAN_SDK") {
                     let vulkan_lib_path = Path::new(&vulkan_path).join("lib");
@@ -1484,12 +1500,25 @@ fn main() {
     }
 
     // OpenMP
-    if cfg!(feature = "openmp") && target_triple.contains("gnu") {
-        if cfg!(feature = "static-openmp") {
-            emit_compiler_static_archive_search_path("libgomp.a");
-            println!("cargo:rustc-link-lib=static=gomp");
+    if cfg!(feature = "openmp") {
+        let openmp_lib = if target_triple.contains("gnu")
+            || target_triple.contains("netbsd")
+            || target_triple.contains("dragonfly")
+        {
+            Some("gomp")
+        } else if target_triple.contains("freebsd") || target_triple.contains("openbsd") {
+            Some("omp")
         } else {
-            println!("cargo:rustc-link-lib=gomp");
+            None
+        };
+
+        if let Some(lib) = openmp_lib {
+            if cfg!(feature = "static-openmp") {
+                emit_compiler_static_archive_search_path(&format!("lib{lib}.a"));
+                println!("cargo:rustc-link-lib=static={lib}");
+            } else {
+                println!("cargo:rustc-link-lib={lib}");
+            }
         }
     }
 
@@ -1505,12 +1534,22 @@ fn main() {
                 }
             }
         }
-        TargetOs::Linux => {
+        TargetOs::Linux
+        | TargetOs::Bsd(BSDVariant::NetBSD)
+        | TargetOs::Bsd(BSDVariant::DragonFlyBSD) => {
             if cfg!(feature = "static-stdcxx") {
                 emit_compiler_static_archive_search_path("libstdc++.a");
                 println!("cargo:rustc-link-lib=static=stdc++");
             } else {
                 println!("cargo:rustc-link-lib=dylib=stdc++");
+            }
+        }
+        TargetOs::Bsd(BSDVariant::FreeBSD) | TargetOs::Bsd(BSDVariant::OpenBSD) => {
+            if cfg!(feature = "static-stdcxx") {
+                emit_compiler_static_archive_search_path("libc++.a");
+                println!("cargo:rustc-link-lib=static=c++");
+            } else {
+                println!("cargo:rustc-link-lib=dylib=c++");
             }
         }
         TargetOs::Apple(ref variant) => {
