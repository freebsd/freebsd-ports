--- cargo-crates/file_test_runner-0.12.1/src/collection/mod.rs	2026-12-09 19:50:41 UTC
+++ cargo-crates/file_test_runner-0.12.1/src/collection/mod.rs
@@ -50,6 +50,31 @@ impl<T> CollectedTestCategory<T> {
     });
   }
 
+  /// Removes the tests whose name contains any of the space separated
+  /// patterns of the `FILE_TEST_RUNNER_SKIP` environment variable, for the
+  /// tests that cannot work in the environment (the equivalent of the
+  /// `--skip` argument of the libtest harness).
+  pub fn skip_children_from_env(&mut self) {
+    if let Ok(skip) = std::env::var("FILE_TEST_RUNNER_SKIP") {
+      let patterns = skip.split_whitespace().collect::<Vec<_>>();
+      if !patterns.is_empty() {
+        self.skip_children(&patterns);
+      }
+    }
+  }
+
+  fn skip_children(&mut self, patterns: &[&str]) {
+    self.children.retain_mut(|mut child| match &mut child {
+      CollectedCategoryOrTest::Category(c) => {
+        c.skip_children(patterns);
+        !c.is_empty()
+      }
+      CollectedCategoryOrTest::Test(t) => {
+        !patterns.iter().any(|p| t.name.contains(p))
+      }
+    });
+  }
+
   pub fn is_empty(&self) -> bool {
     for child in &self.children {
       match child {
@@ -221,6 +246,7 @@ pub fn collect_tests<TData>(
   if let Some(filter) = &maybe_filter {
     category.filter_children(filter);
   }
+  category.skip_children_from_env();
 
   Ok(category)
 }
