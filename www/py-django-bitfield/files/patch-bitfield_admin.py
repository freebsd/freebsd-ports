Description: Since Django 5.0 the values of FieldListFilter.used_parameters
  are lists, so BitFieldListFilter.queryset() passed a list to BitHandler
  and the admin changelist failed with TypeError once the filter was used.
  Take the last value, as Django's own filters do.
Issue ID: https://github.com/disqus/django-bitfield/pull/140
Changeset: none
TODO: Drop once a release includes the fix.

--- bitfield/admin.py.orig	2026-01-19 20:10:21 UTC
+++ bitfield/admin.py
@@ -26,8 +26,9 @@ class BitFieldListFilter(FieldListFilter
             field, request, params, model, model_admin, field_path)
 
     def queryset(self, request, queryset):
+        # Since Django 5.0 the values of used_parameters are lists
         filter_kwargs = dict(
-            (p, BitHandler(v, ()))
+            (p, BitHandler(v[-1] if isinstance(v, list) else v, ()))
             for p, v in self.used_parameters.items()
         )
         if not filter_kwargs:
