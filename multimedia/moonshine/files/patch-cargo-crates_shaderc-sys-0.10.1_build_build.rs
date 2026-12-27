--- cargo-crates/shaderc-sys-0.10.1/build/build.rs.orig	2026-12-13 23:02:55 UTC
+++ cargo-crates/shaderc-sys-0.10.1/build/build.rs
@@ -357,7 +357,7 @@ fn main() {
             }
         } {
             match (target_os.as_str(), target_env.as_str()) {
-                ("linux" | "android", _) => {
+                ("linux" | "android" | "freebsd", _) => {
                     println!("cargo:rustc-link-search=native={search_dir_str}");
                     println!("cargo:rustc-link-lib={lib_kind}={lib_name}");
                     return;
