--- build.rs.orig	2026-12-23 08:43:29 UTC
+++ build.rs
@@ -26,10 +26,12 @@ fn main() -> Result<(), Box<dyn std::error::Error>> {
 fn main() -> Result<(), Box<dyn std::error::Error>> {
     println!("cargo:rerun-if-changed=src/cli.rs");
 
-    let outdir = std::env::var("OUT_DIR").unwrap();
-    let dest = Path::new(&outdir).ancestors().nth(3).unwrap();
-    std::fs::create_dir_all(&dest.join("completions"))?;
-    std::fs::create_dir_all(&dest.join("man"))?;
+    let outdir = std::env::var_os("ASSETS_DIR")
+        .or_else(|| std::env::var_os("OUT_DIR"))
+        .unwrap();
+    let dest = Path::new(&outdir);
+    std::fs::create_dir_all(dest.join("completions"))?;
+    std::fs::create_dir_all(dest.join("man"))?;
     completions(&dest.join("completions"))?;
     manpage(&dest.join("man"))?;
 
