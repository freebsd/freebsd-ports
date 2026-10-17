Description: collections.Iterable was removed in Python 3.10; use
  collections.abc.Iterable in Schema.reload().
Issue ID: https://github.com/FirebirdSQL/fdb/pull/125
Changeset: none (fdb 2.0.4 still uses collections.Iterable)
TODO: Submit upstream; drop once a release includes the fix.

--- fdb/schema.py.orig	2020-02-01 19:00:00 UTC
+++ fdb/schema.py
@@ -25,7 +25,7 @@ from fdb.utils import LateBindingPropert
 import string
 import weakref
 from itertools import groupby
-import collections
+import collections.abc
 
 # Firebird field type codes
 FBT_SMALLINT = 7
@@ -495,7 +495,7 @@ class Schema(Visitable):
 
     def __clear(self, data=None):
         if data:
-            if not isinstance(data, collections.Iterable):
+            if not isinstance(data, collections.abc.Iterable):
                 data = (data, )
         else:
             data = range(1, SCHEMA_FILTERS + 1)
