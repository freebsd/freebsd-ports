Description: TableReservation.iterkeys() and itervalues() called the
  Python 2 dict methods (AttributeError on Python 3); iterate over keys()
  and values() instead.
Issue ID: https://github.com/FirebirdSQL/fdb/pull/125
Changeset: none (fdb 2.0.4 still calls them)
TODO: Submit upstream; drop once a release includes the fix.

--- fdb/fbcore.py.orig	2020-02-01 19:00:00 UTC
+++ fdb/fbcore.py
@@ -5474,9 +5474,9 @@ class TableReservation(object):
     def items(self):
         return self._res.items()
     def iterkeys(self):
-        return self._res.iterkeys()
+        return iter(self._res.keys())
     def itervalues(self):
-        return self._res.itervalues()
+        return iter(self._res.values())
     def iteritems(self):
         ### Todo: verify handling of P version differences
         if PYTHON_MAJOR_VER == 3:
