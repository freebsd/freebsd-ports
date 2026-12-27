--- src/py_build_cmake/config/options/pyproject_options.py.orig	2026-12-16 02:49:54 UTC
+++ src/py_build_cmake/config/options/pyproject_options.py
@@ -459,11 +459,12 @@ def get_options(project_path: Path | PurePosixPath, *,
                               append_by_default=True),
     ])  # fmt: skip
 
-    # [tool.py-build-cmake.{linux,windows,mac}]
+    # [tool.py-build-cmake.{linux,windows,mac,freebsd}]
     for system, system_name in (
         ("linux", "Linux"),
         ("windows", "Windows"),
         ("mac", "macOS"),
+        ("freebsd", "FreeBSD"),
         ("pyodide", "Pyodide"),
     ):
         opt = pbc.insert(
