-- Use the compiler script that is actually present in the source tree.
-- Upstream 7.0.4 still references dist/compiler.mjs, but the release ships it as tools/compiler.mjs.

--- tools/maint/gen_sig_info.py.orig	2026-12-08 19:23:46 UTC
+++ tools/maint/gen_sig_info.py
@@ -321,7 +321,7 @@ def extract_sig_info(sig_info, extra_settings=None, ex
   utils.safe_ensure_dirs(utils.path_from_root('out'))
   settings_json = utils.path_from_root('out/gen_sig_info_settings.json')
   utils.write_file(settings_json, json.dumps(settings))
-  output = shared.run_js_tool(utils.path_from_root('dist/compiler.mjs'),
+  output = shared.run_js_tool(utils.path_from_root('tools/compiler.mjs'),
                               ['--symbols-only', settings_json],
                               stdout=subprocess.PIPE)
 
