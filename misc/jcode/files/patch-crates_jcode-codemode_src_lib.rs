--- crates/jcode-codemode/src/lib.rs.orig	2026-12-31 00:00:00 UTC
+++ crates/jcode-codemode/src/lib.rs	2027-01-01 16:00:00 UTC
@@ -21,12 +21,11 @@
 use std::sync::Arc;
 use std::time::Duration;
 
-#[cfg(not(target_os = "freebsd"))]
 mod engine;
 
 /// Whether this build includes the QuickJS engine. False on FreeBSD, where
 /// rquickjs has no prebuilt bindings.
-pub const AVAILABLE: bool = cfg!(not(target_os = "freebsd"));
+pub const AVAILABLE: bool = true;
 
 /// A tool the script may call through `tools.<name>(args)`.
 #[derive(Debug, Clone)]
@@ -91,7 +90,6 @@
 ///
 /// Must be called from within a Tokio runtime; host calls are spawned onto it.
 /// Dropping the returned future cancels the script.
-#[cfg(not(target_os = "freebsd"))]
 pub async fn run(
     code: String,
     host: Arc<dyn Host>,
@@ -100,23 +98,6 @@
     limits: Limits,
 ) -> RunOutput {
     engine::run(code, host, tools, store, limits).await
-}
-
-/// FreeBSD builds have no JavaScript engine. Report that instead of failing
-/// the whole build.
-#[cfg(target_os = "freebsd")]
-pub async fn run(
-    _code: String,
-    _host: Arc<dyn Host>,
-    _tools: Vec<ToolInfo>,
-    store: Map<String, Value>,
-    _limits: Limits,
-) -> RunOutput {
-    RunOutput {
-        error: Some("codemode is not available on FreeBSD builds".into()),
-        store,
-        ..RunOutput::default()
-    }
 }
 
 /// Decode a tool's text output into the most useful script value: parsed JSON
@@ -132,5 +113,5 @@
     Value::String(text.to_string())
 }
 
-#[cfg(all(test, not(target_os = "freebsd")))]
+#[cfg(test)]
 mod tests;
