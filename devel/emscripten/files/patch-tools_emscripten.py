-- Use the compiler script that is actually present in the source tree.
-- Upstream 7.0.4 still references dist/compiler.mjs, but the release ships it as tools/compiler.mjs.

--- tools/emscripten.py.orig	2026-12-08 19:23:15 UTC
+++ tools/emscripten.py
@@ -261,7 +261,7 @@ def compile_javascript(symbols_only=False):
   args = ['-']
   if symbols_only:
     args += ['--symbols-only']
-  return shared.run_js_tool(path_from_root('dist/compiler.mjs'),
+  return shared.run_js_tool(path_from_root('tools/compiler.mjs'),
                             args, input=settings_json, stdout=subprocess.PIPE)
 
 
