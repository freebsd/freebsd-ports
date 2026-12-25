--- tests/util/lib/lib.rs.orig	2026-12-22 11:51:15 UTC
+++ tests/util/lib/lib.rs
@@ -261,7 +261,11 @@ pub fn target_dir() -> PathRef {
 
 pub fn target_dir() -> PathRef {
   let current_exe = std::env::current_exe().unwrap();
-  let target_dir = current_exe.parent().unwrap().parent().unwrap();
+  let mut target_dir = current_exe.parent().unwrap().parent().unwrap();
+  // cargo 1.100+ build-dir layout: <profile>/build/<pkg>/<hash>/out/<exe>
+  if current_exe.parent().unwrap().file_name() == Some("out".as_ref()) {
+    target_dir = current_exe.ancestors().nth(5).unwrap();
+  }
   PathRef::new(target_dir)
 }
 
@@ -299,6 +303,9 @@ pub fn platform_dir_name() -> &'static str {
     "mac"
   } else if cfg!(target_os = "windows") {
     "win"
+  } else if cfg!(target_os = "freebsd") {
+    // no prebuilt tools are provided for FreeBSD; only used to form paths
+    "freebsd64"
   } else {
     unreachable!()
   }
@@ -783,4 +790,5 @@ pub fn collect_and_filter_tests(
   if let Some(filter) = file_test_runner::collection::parse_cli_arg_filter() {
     main_category.filter_children(&filter);
   }
+  main_category.skip_children_from_env();
 }
