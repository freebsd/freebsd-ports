--- tests/unit/customizations/agenttoolkit/test_atomic.py.orig	2026-11-18 19:30:50 UTC
+++ tests/unit/customizations/agenttoolkit/test_atomic.py
@@ -87,6 +87,14 @@ def test_exchange_is_used_when_available(live):
 def test_exchange_is_used_when_available(live):
     if atomic._load_exchange() is None:
         pytest.skip('atomic exchange is not available on this platform')
+    probe_a = atomic.make_staging_dir(str(live))
+    probe_b = atomic.make_staging_dir(str(live))
+    try:
+        if not atomic._exchange(probe_a, probe_b):
+            pytest.skip('atomic exchange is not supported on this filesystem')
+    finally:
+        atomic._remove_tree(probe_a)
+        atomic._remove_tree(probe_b)
     staging = _staging_for(live, {'SKILL.md': 'new'})
     with patch.object(atomic, '_rename') as rename:
         atomic.swap_into_place(staging, str(live))
