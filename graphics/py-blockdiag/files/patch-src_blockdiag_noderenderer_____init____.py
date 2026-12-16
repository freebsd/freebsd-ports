Keep NodeShape importable from blockdiag.noderenderer for backward
compatibility, and load the node renderer entry points with
importlib.metadata instead of pkg_resources, which needs setuptools at
run time and is gone in setuptools 82.
Upstream issue: https://github.com/blockdiag/blockdiag/issues/186

--- src/blockdiag/noderenderer/__init__.py.orig	2021-12-06 16:43:47 UTC
+++ src/blockdiag/noderenderer/__init__.py
@@ -15,14 +15,15 @@ from __future__ import division
 
 from __future__ import division
 
-import pkg_resources
+from importlib.metadata import entry_points
+from blockdiag.noderenderer.base import NodeShape  # NOQA: backward compatibility
 
 renderers = {}
 searchpath = []
 
 
 def init_renderers():
-    for plugin in pkg_resources.iter_entry_points('blockdiag_noderenderer'):
+    for plugin in entry_points(group='blockdiag_noderenderer'):
         module = plugin.load()
         if hasattr(module, 'setup'):
             module.setup(module)
