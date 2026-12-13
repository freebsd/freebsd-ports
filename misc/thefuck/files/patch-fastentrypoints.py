Handle both pkg_resources and importlib.metadata Distribution objects:
setuptools 81 passes the latter, which has no as_requirement().

Stopgap: setup.py itself still imports pkg_resources, removed in
setuptools 82.  https://github.com/nvbn/thefuck/issues/1552

--- fastentrypoints.py.orig	2026-12-12 23:22:04 UTC
+++ fastentrypoints.py
@@ -59,15 +59,26 @@ def get_args(cls, dist, header=None):
     """
     if header is None:
         header = cls.get_header()
-    spec = str(dist.as_requirement())
+    # newer setuptools (81.0.0) passes an importlib.metadata.Distribution
+    # instead of a pkg_resources.Distribution
+    if hasattr(dist, 'entry_points'):
+        spec = '{0}=={1}'.format(dist.name, dist.version)
+    else:
+        spec = str(dist.as_requirement())
     for type_ in 'console', 'gui':
         group = type_ + '_scripts'
-        for name, ep in dist.get_entry_map(group).items():
+        if hasattr(dist, 'entry_points'):
+            eps = [(ep.name, ep.module, ep.attr.split('.'))
+                   for ep in dist.entry_points.select(group=group)]
+        else:
+            eps = [(name, ep.module_name, list(ep.attrs))
+                   for name, ep in dist.get_entry_map(group).items()]
+        for name, module_name, attrs in eps:
             # ensure_safe_name
             if re.search(r'[\\/]', name):
                 raise ValueError("Path separators not allowed in script names")
             script_text = TEMPLATE.format(
-                          ep.module_name, ep.attrs[0], '.'.join(ep.attrs),
+                          module_name, attrs[0], '.'.join(attrs),
                           spec, group, name)
             args = cls._get_script_args(type_, name, header, script_text)
             for res in args:
