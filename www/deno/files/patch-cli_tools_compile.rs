--- cli/tools/compile.rs	2026-12-07 15:28:39 UTC
+++ cli/tools/compile.rs
@@ -1459,6 +1459,44 @@ mod test {
   }
 
   #[tokio::test]
+  async fn resolve_compile_executable_output_path_target_freebsd() {
+    let http_client = HttpClientProvider::new(None, None);
+    let npm_api = TestNpmRegistryApi::default();
+    let npm_version_resolver = NpmVersionResolver::default();
+    let bin_name_resolver =
+      BinNameResolver::new(&http_client, &npm_api, &npm_version_resolver);
+    let path = resolve_compile_executable_output_path(
+      &bin_name_resolver,
+      &CompileFlags {
+        source_file: "mod.ts".to_string(),
+        output: Some(String::from("./file")),
+        args: Vec::new(),
+        target: Some("x86_64-unknown-freebsd".to_string()),
+        no_terminal: false,
+        icon: None,
+        include: Default::default(),
+        exclude: Default::default(),
+        eszip: true,
+        self_extracting: false,
+        bundle: false,
+        app_name: None,
+        minify: false,
+        exclude_unused_npm: false,
+        engine: Default::default(),
+      },
+      &resolve_cwd(None).unwrap(),
+      false,
+    )
+    .await
+    .unwrap();
+
+    // no extension, no matter what the operating system is
+    // because the target was specified as freebsd
+    // https://github.com/denoland/deno/issues/9667
+    assert_eq!(path.file_name().unwrap(), "file");
+  }
+
+  #[tokio::test]
   async fn resolve_compile_executable_output_path_target_windows() {
     let http_client = HttpClientProvider::new(None, None);
     let npm_api = TestNpmRegistryApi::default();
