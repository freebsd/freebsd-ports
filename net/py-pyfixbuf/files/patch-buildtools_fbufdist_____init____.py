--- buildtools/fbufdist/__init__.py.orig	2026-12-22 15:21:18 UTC
+++ buildtools/fbufdist/__init__.py
@@ -146,7 +146,7 @@
                        'export_symbols', 'swig_opts', 'depends', 'language']
                       if getattr(ext, k, None) != None)
         sources = params['sources']
-        if self.distribution.source_dir:
+        if self.distribution.source_dir and os.path.normpath(self.distribution.source_dir) != ".":
             for fn in sources:
                 fn = os.path.join(self.get_package_dir(), fn)
                 self.mkpath(os.path.dirname(os.path.join(self.build_lib, fn)))
