--- packages/desktop/apps/web/src/web.rs.orig	2026-12-20 06:36:25 UTC
+++ packages/desktop/apps/web/src/web.rs
@@ -125,6 +125,10 @@
 /// microtask futures via `opencode_kit::async_task` without blocking the page.
 #[wasm_bindgen]
 pub fn start(server: Option<String>, password: Option<String>) {
+    opencode_feature_settings::configure(opencode_feature_settings::SettingsConfig {
+        build_channel: option_env!("OPENCODE_CHANNEL").unwrap_or("web"),
+        build_version: option_env!("OPENCODE_VERSION").unwrap_or("dev"),
+    });
     let pointer = initial_pointer();
     opencode_ui::style::set_pointer(pointer & 1 != 0, pointer & 2 != 0);
     let cpu_only = initial_cpu_canvas_only();
