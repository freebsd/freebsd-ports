Description: Add a minimal smoke test since the sdist ships no tests.
Issue ID: none
Changeset: none
TODO: Drop if upstream ships tests.

--- tests/test_smoke.py.orig	2026-12-08 03:47:04 UTC
+++ tests/test_smoke.py
@@ -0,0 +1,3 @@
+def test_import():
+    import modelindex
+    import modelindex.models
