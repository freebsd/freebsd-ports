--- src/pymadness/src/pymadness/__init__.py.orig	2026-12-15 05:42:02 UTC
+++ src/pymadness/src/pymadness/__init__.py
@@ -59,32 +59,30 @@ import importlib as _importlib, os as _os, sys as _sys
 # isn't automatically added, e.g. in Jupyter kernels.
 import importlib as _importlib, os as _os, sys as _sys
 
+# In a wheel/install tree the compiled extension lives next to this file.
+_pkg_dir = _os.path.dirname(_os.path.abspath(__file__))
+if _pkg_dir not in _sys.path:
+    _sys.path.insert(0, _pkg_dir)
 try:
     _importlib.import_module("_pymadness")
 except ModuleNotFoundError:
-    _parent = _os.path.dirname(_os.path.dirname(_os.path.abspath(__file__)))
-    if _parent not in _sys.path:
-        _sys.path.insert(0, _parent)
-    try:
-        _importlib.import_module("_pymadness")
-    except ModuleNotFoundError:
-        # Provide a helpful error message
-        import glob as _glob
-        _so_files = _glob.glob(_os.path.join(_parent, "_pymadness*"))
-        _py_ver = f"cpython-{_sys.version_info.major}{_sys.version_info.minor}"
-        _msg = (
-            f"Cannot find the _pymadness extension module.\n"
-            f"  Looked in: {_parent}\n"
-            f"  Found:     {_so_files or 'nothing'}\n"
-            f"  Running:   Python {_sys.version.split()[0]} ({_py_ver})\n"
-            f"\n"
-            f"Common causes:\n"
-            f"  1. pymadness was built with a different Python version.\n"
-            f"     Rebuild with: cmake --build <builddir> --target _pymadness\n"
-            f"  2. The build directory is not on sys.path.\n"
-            f"     Add to your notebook:  import sys; sys.path.insert(0, '{_parent}')\n"
-        )
-        raise ModuleNotFoundError(_msg) from None
+    # Provide a helpful error message
+    import glob as _glob
+    _so_files = _glob.glob(_os.path.join(_pkg_dir, "_pymadness*"))
+    _py_ver = f"cpython-{_sys.version_info.major}{_sys.version_info.minor}"
+    _msg = (
+        f"Cannot find the _pymadness extension module.\n"
+        f"  Looked in: {_pkg_dir}\n"
+        f"  Found:     {_so_files or 'nothing'}\n"
+        f"  Running:   Python {_sys.version.split()[0]} ({_py_ver})\n"
+        f"\n"
+        f"Common causes:\n"
+        f"  1. pymadness was built with a different Python version.\n"
+        f"     Rebuild with: cmake --build <builddir> --target _pymadness\n"
+        f"  2. The build directory is not on sys.path.\n"
+        f"     Add to your notebook:  import sys; sys.path.insert(0, '{_pkg_dir}')\n"
+    )
+    raise ModuleNotFoundError(_msg) from None
 
 del _importlib, _os, _sys
 
