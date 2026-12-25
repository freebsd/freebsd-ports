--- cargo-crates/libnghttp2-1.68.0/build.rs.orig	2026-12-24 17:12:44 UTC
+++ cargo-crates/libnghttp2-1.68.0/build.rs
@@ -60,9 +60,52 @@ const HEADERS: &[&str] = &[
   "nghttp2/lib/nghttp2_time.h",
 ];
 
+/// Links the system libnghttp2 found by pkg-config, and generates the
+/// bindings from its header, instead of building the bundled copy.
+fn use_system_nghttp2(out_dir: &Path) {
+  let pkg_config = env::var("PKG_CONFIG").unwrap_or("pkg-config".to_string());
+  let query = |args: &[&str]| -> Vec<String> {
+    let output = std::process::Command::new(&pkg_config)
+      .args(args)
+      .arg(format!("libnghttp2 >= {}", env::var("CARGO_PKG_VERSION").unwrap()))
+      .output()
+      .expect("could not run pkg-config");
+    assert!(
+      output.status.success(),
+      "pkg-config libnghttp2 failed: {}",
+      String::from_utf8_lossy(&output.stderr)
+    );
+    String::from_utf8(output.stdout)
+      .unwrap()
+      .split_whitespace()
+      .map(str::to_string)
+      .collect()
+  };
+
+  let include_dir = query(&["--variable=includedir"])
+    .into_iter()
+    .next()
+    .expect("libnghttp2 has no includedir");
+  for flag in query(&["--libs"]) {
+    if let Some(dir) = flag.strip_prefix("-L") {
+      println!("cargo:rustc-link-search=native={dir}");
+    } else if let Some(lib) = flag.strip_prefix("-l") {
+      println!("cargo:rustc-link-lib=dylib={lib}");
+    }
+  }
+  generate_bindings(out_dir, Path::new(&include_dir));
+  println!("cargo:rerun-if-env-changed=LIBNGHTTP2_SYS_USE_PKG_CONFIG");
+  println!("cargo:rerun-if-env-changed=PKG_CONFIG");
+  println!("cargo:rerun-if-changed=build.rs");
+}
+
 fn main() {
   let out_dir = PathBuf::from(env::var_os("OUT_DIR").expect("OUT_DIR not set"));
   let target = env::var("TARGET").expect("TARGET not set");
+
+  if env::var_os("LIBNGHTTP2_SYS_USE_PKG_CONFIG").is_some() {
+    return use_system_nghttp2(&out_dir);
+  }
 
   let nghttp2_version = parse_nghttp2_version();
 
