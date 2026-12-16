Description: Use next(i) instead of the Python 2 i.next() iterator method.
  On Python 3 i.next() raises AttributeError (only StopIteration is
  caught), so saving abbreviations from the GTK settings dialog fails.
Issue ID: none
Changeset: none (fixed on the upstream develop branch, not in a release)
TODO: Drop when updating to a release that contains the changeset.

--- lib/autokey/gtkui/dialogs.py.orig	2022-06-05 23:28:30 UTC
+++ lib/autokey/gtkui/dialogs.py
@@ -333,7 +333,7 @@ class AbbrSettingsDialog(DialogBase):
         # TODO: list comprehension or for loop, instead of manual loop
         try:
             while True:
-                text = model.get_value(i.next().iter, 0)
+                text = model.get_value(next(i).iter, 0)
                 ret.append(text)
                 # ret.append(text.decode("utf-8"))
         except StopIteration:
