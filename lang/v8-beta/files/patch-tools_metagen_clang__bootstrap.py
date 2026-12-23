--- tools/metagen/clang_bootstrap.py.orig	2026-12-23 07:26:28 UTC
+++ tools/metagen/clang_bootstrap.py
@@ -135,6 +135,15 @@ def bootstrap_native(native_so: str,
     sys.exit(1)
   cindex.Config.set_library_file(native_so)
 
+  # cindex before LLVM 21 defines Cursor.__eq__ without __hash__, which
+  # makes cursors unhashable; metagen keeps them in sets.  Its __eq__ also
+  # passes non-Cursor operands such as None to libclang, which fails.
+  if cindex.Cursor.__hash__ is None:
+    _cursor_eq = cindex.Cursor.__eq__
+    cindex.Cursor.__eq__ = lambda self, other: (
+        isinstance(other, cindex.Cursor) and _cursor_eq(self, other))
+    cindex.Cursor.__hash__ = lambda self: self.hash
+
   get_version = getattr(cindex.Config(), "get_clang_version", None)
   version = get_version() if get_version else None
   major = _parse_clang_major(version) if version else None
