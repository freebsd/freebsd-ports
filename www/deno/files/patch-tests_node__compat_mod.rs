--- tests/node_compat/mod.rs	2026-12-09 23:00:01 UTC
+++ tests/node_compat/mod.rs
@@ -150,6 +150,9 @@
     });
   }
 
+  let mut category = category;
+  category.skip_children_from_env();
+
   // Apply sharding if CI_SHARD_INDEX / CI_SHARD_TOTAL are set
   let category =
     if let Some(shard) = test_util::test_runner::ShardConfig::from_env() {
@@ -445,7 +448,17 @@
 }
 
 fn platform_expectation(config: &TestConfig) -> Option<&PlatformExpectation> {
-  let os = std::env::consts::OS;
+  // FreeBSD is not in the configuration: a Unix between Linux and macOS, it
+  // is not expected to pass what is disabled on either
+  if std::env::consts::OS == "freebsd" {
+    if let Some(PlatformExpectation::Enabled(false)) = &config.darwin {
+      return config.darwin.as_ref();
+    }
+  }
+  let os = match std::env::consts::OS {
+    "freebsd" => "linux",
+    os => os,
+  };
   let arch = std::env::consts::ARCH;
   match (os, arch) {
     ("linux", "aarch64") => {
