Load processor plugins with importlib.metadata instead of pkg_resources,
which needs setuptools at run time and is gone in setuptools 82.

--- src/anyconfig/processors.py.orig	2019-04-29 14:01:08 UTC
+++ src/anyconfig/processors.py
@@ -12,7 +12,7 @@ import operator
 from __future__ import absolute_import
 
 import operator
-import pkg_resources
+from importlib.metadata import entry_points
 
 import anyconfig.compat
 import anyconfig.ioinfo
@@ -28,7 +28,7 @@ def _load_plugins_itr(pgroup, safe=True):
     """
     .. seealso:: the doc of :func:`load_plugins`
     """
-    for res in pkg_resources.iter_entry_points(pgroup):
+    for res in entry_points(group=pgroup):
         try:
             yield res.load()
         except ImportError:
