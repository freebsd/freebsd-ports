Description: Execute the version file in an explicit namespace; locals() no
  longer sees exec() results on Python 3.13 (PEP 667).
Issue ID: none
Changeset: none
TODO: Submit upstream; drop once a release includes the fix.

--- setup.py.orig	2025-03-04 12:20:27 UTC
+++ setup.py
@@ -27,9 +27,10 @@ def choose_requirement(primary, secondar
 
 
 def get_version():
+    ns = {}
     with open(version_file) as f:
-        exec(compile(f.read(), version_file, 'exec'))
-    return locals()['__version__']
+        exec(compile(f.read(), version_file, 'exec'), ns)
+    return ns['__version__']
 
 
 def parse_requirements(fname='requirements/runtime.txt', with_version=True):
