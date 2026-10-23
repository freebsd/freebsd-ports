Description: Use importlib.metadata instead of pkg_resources in
  is_installed(), get_installed_path() and package2module() (backported from
  upstream main), so mmengine does not need setuptools at run time.
Issue ID: https://github.com/open-mmlab/mmengine/pull/1676
  https://github.com/open-mmlab/mmengine/pull/1689
Changeset: https://github.com/open-mmlab/mmengine/commit/b5d3580255358a5d1713dafce97f20350689c3a7
  https://github.com/open-mmlab/mmengine/commit/bc3954448d4835b078b2ed8bbd2ea34a22bbfefb
  https://github.com/open-mmlab/mmengine/commit/560280ee171a069359e36b30ea01e6e905fd1ae7
  (together with the follow-ups 35601b1, e1fc178, 9ef0785, c74ff18 and
  5804366 from the same two pull requests, this is upstream main's
  package_utils.py, also shipped in v0.11.0rc3)
TODO: Drop when updating to 0.11.0 or later.

--- mmengine/utils/package_utils.py.orig	2025-03-04 12:20:27 UTC
+++ mmengine/utils/package_utils.py
@@ -1,6 +1,7 @@
 # Copyright (c) OpenMMLab. All rights reserved.
 import os.path as osp
 import subprocess
+from importlib.metadata import PackageNotFoundError, distribution
 
 
 def is_installed(package: str) -> bool:
@@ -9,28 +10,19 @@ def is_installed(package: str) -> bool:
     Args:
         package (str): Name of package to be checked.
     """
-    # When executing `import mmengine.runner`,
-    # pkg_resources will be imported and it takes too much time.
-    # Therefore, import it in function scope to save time.
     import importlib.util
 
-    import pkg_resources
-    from pkg_resources import get_distribution
+    # First check if it's an importable module
+    spec = importlib.util.find_spec(package)
+    if spec is not None and spec.origin is not None:
+        return True
 
-    # refresh the pkg_resources
-    # more datails at https://github.com/pypa/setuptools/issues/373
-    importlib.reload(pkg_resources)
+    # If not found as module, check if it's a distribution package
     try:
-        get_distribution(package)
+        distribution(package)
         return True
-    except pkg_resources.DistributionNotFound:
-        spec = importlib.util.find_spec(package)
-        if spec is None:
-            return False
-        elif spec.origin is not None:
-            return True
-        else:
-            return False
+    except PackageNotFoundError:
+        return False
 
 
 def get_installed_path(package: str) -> str:
@@ -39,56 +31,65 @@ def get_installed_path(package: str) ->
     Args:
         package (str): Name of package.
 
+    Returns:
+        str: The installed path of the package.
+
     Example:
         >>> get_installed_path('mmcls')
         >>> '.../lib/python3.7/site-packages/mmcls'
     """
     import importlib.util
 
-    from pkg_resources import DistributionNotFound, get_distribution
-
-    # if the package name is not the same as module name, module name should be
-    # inferred. For example, mmcv-full is the package name, but mmcv is module
-    # name. If we want to get the installed path of mmcv-full, we should concat
-    # the pkg.location and module name
-    try:
-        pkg = get_distribution(package)
-    except DistributionNotFound as e:
-        # if the package is not installed, package path set in PYTHONPATH
-        # can be detected by `find_spec`
-        spec = importlib.util.find_spec(package)
-        if spec is not None:
-            if spec.origin is not None:
-                return osp.dirname(spec.origin)
-            else:
-                # `get_installed_path` cannot get the installed path of
-                # namespace packages
-                raise RuntimeError(
-                    f'{package} is a namespace package, which is invalid '
-                    'for `get_install_path`')
-        else:
-            raise e
-
-    possible_path = osp.join(pkg.location, package)  # type: ignore
-    if osp.exists(possible_path):
-        return possible_path
-    else:
-        return osp.join(pkg.location, package2module(package))  # type: ignore
+    # Resolve the location through the import machinery rather than the
+    # distribution `location`. `find_spec` correctly handles regular,
+    # editable (installs that expose the module via a `.pth`/import hook while
+    # the files live outside site-packages), and `PYTHONPATH` installs, whereas
+    # distribution metadata reports the site-packages directory even when the
+    # module is not physically there.
+    module_name = package2module(package)
+    spec = importlib.util.find_spec(module_name)
+    if spec is None:
+        raise PackageNotFoundError(f'Package {package} is not installed')
+
+    if spec.origin is not None:
+        return osp.dirname(spec.origin)
+    if spec.submodule_search_locations:
+        return spec.submodule_search_locations[0]
+    # A namespace package has neither an origin nor a single concrete location.
+    raise RuntimeError(
+        f'{package} is a namespace package, which is invalid for '
+        '`get_installed_path`')
 
 
-def package2module(package: str):
+def package2module(package: str) -> str:
     """Infer module name from package.
 
     Args:
         package (str): Package to infer module name.
+
+    Returns:
+        str: The inferred module name.
     """
-    from pkg_resources import get_distribution
-    pkg = get_distribution(package)
-    if pkg.has_metadata('top_level.txt'):
-        module_name = pkg.get_metadata('top_level.txt').split('\n')[0]
-        return module_name
-    else:
-        raise ValueError(f'can not infer the module name of {package}')
+    import importlib.util
+
+    # The importable module name usually matches the package name. Probing the
+    # import machinery first also covers editable installs, whose
+    # `top_level.txt` may be absent even though the module is importable.
+    if importlib.util.find_spec(package) is not None:
+        return package
+
+    # Distribution name differs from the module name (e.g. `mmcv-full` ->
+    # `mmcv`); recover the top-level module from distribution metadata.
+    dist = distribution(package)
+    top_level_text = dist.read_text('top_level.txt')
+    if top_level_text is not None:
+        lines = [
+            line.strip() for line in top_level_text.splitlines()
+            if line.strip()
+        ]
+        if lines:
+            return lines[0]
+    raise ValueError(f'can not infer the module name of {package}')
 
 
 def call_command(cmd: list) -> None:
