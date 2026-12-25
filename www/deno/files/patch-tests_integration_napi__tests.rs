--- tests/integration/napi_tests.rs	2026-12-09 23:00:01 UTC
+++ tests/integration/napi_tests.rs
@@ -47,7 +47,13 @@ fn napi_build() {
       cc.current_dir(napi_tests_path());
 
       #[cfg(not(target_os = "macos"))]
-      let c_module = cc.arg(src).arg("-shared").arg("-o").arg(&out);
+      let c_module = cc
+        .arg(src)
+        .arg("-shared")
+        // FreeBSD's cc does not make position independent code by default
+        .arg("-fPIC")
+        .arg("-o")
+        .arg(&out);
 
       #[cfg(target_os = "macos")]
       let c_module = {
