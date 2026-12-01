Description: Register int dumpers for Bit and BitHandler with psycopg 3,
  keeping the psycopg2 path.
Issue ID: https://github.com/disqus/django-bitfield/pull/139
Changeset: none
TODO: Drop once a release includes the fix.

--- bitfield/types.py.orig	2026-01-19 20:10:21 UTC
+++ bitfield/types.py
@@ -253,7 +253,27 @@ except ImproperlyConfigured:
 
 try:
     from django.db.backends.postgresql.base import Database
-    Database.extensions.register_adapter(Bit, lambda x: Database.extensions.AsIs(int(x)))
-    Database.extensions.register_adapter(BitHandler, lambda x: Database.extensions.AsIs(int(x)))
+    if hasattr(Database, 'extensions'):
+        # psycopg2
+        Database.extensions.register_adapter(Bit, lambda x: Database.extensions.AsIs(int(x)))
+        Database.extensions.register_adapter(BitHandler, lambda x: Database.extensions.AsIs(int(x)))
+    else:
+        # psycopg 3
+        from psycopg.types.numeric import Int8BinaryDumper, Int8Dumper
+
+        class _IntDumper(Int8Dumper):
+            def dump(self, obj):
+                return super().dump(int(obj))
+
+            def quote(self, obj):
+                return super().quote(int(obj))
+
+        class _IntBinaryDumper(Int8BinaryDumper):
+            def dump(self, obj):
+                return super().dump(int(obj))
+
+        for _cls in (Bit, BitHandler):
+            Database.adapters.register_dumper(_cls, _IntDumper)
+            Database.adapters.register_dumper(_cls, _IntBinaryDumper)
 except ImproperlyConfigured:
     pass
