Description: Execute the version file in an explicit namespace; locals() no
  longer sees exec() results on Python 3.13 (PEP 667).
Issue ID: none
Changeset: none
TODO: Submit upstream; drop once a release includes the fix.

--- setup.py.orig	2024-01-05 06:24:26 UTC
+++ setup.py
@@ -23,9 +23,10 @@ version_file = 'mmdet/version.py'
 
 
 def get_version():
+    ns = {}
     with open(version_file, 'r') as f:
-        exec(compile(f.read(), version_file, 'exec'))
-    return locals()['__version__']
+        exec(compile(f.read(), version_file, 'exec'), ns)
+    return ns['__version__']
 
 
 def make_cuda_ext(name, module, sources, sources_cuda=[]):
