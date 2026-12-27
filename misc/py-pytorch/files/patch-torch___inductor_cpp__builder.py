--- torch/_inductor/cpp_builder.py.orig	2026-12-17 17:13:15 UTC
+++ torch/_inductor/cpp_builder.py
@@ -1529,6 +1529,10 @@ def _get_torch_related_args(
     if _IS_WINDOWS:
         libraries.append("sleef")
 
+    if sys.platform.startswith("freebsd"):
+        include_dirs.append("/usr/local/include")
+        libraries.append("sleef")
+
     return include_dirs, libraries_dirs, libraries
 
 
