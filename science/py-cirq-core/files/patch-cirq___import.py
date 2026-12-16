-- Fix compatibility with third-party meta path finders that do not accept keyword
-- arguments in find_spec(). The pynvml redirector finder installed by devel/py-pynvml
-- uses positional-only parameters, causing cirq to fail importing any module.
-- No upstream issue has been filed for this compatibility problem yet.
--- cirq/_import.py.orig	2026-12-11 08:48:34 UTC
+++ cirq/_import.py
@@ -65,7 +65,11 @@ class InstrumentedFinder(abc.MetaPathFinder):
 
     def find_spec(self, fullname: str, path: Any = None, target: Any = None) -> Any:
         components = fullname.split('.')
-        spec = self.finder.find_spec(fullname, path=path, target=target)
+        try:
+            spec = self.finder.find_spec(fullname, path=path, target=target)
+        except TypeError:
+            # Some third-party meta path finders do not accept keyword arguments.
+            spec = self.finder.find_spec(fullname, path, target)
         if spec is None:
             return None
         if components[: len(self.match_components)] == self.match_components:
