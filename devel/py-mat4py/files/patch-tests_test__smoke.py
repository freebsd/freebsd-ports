--- tests/test_smoke.py.orig	2026-12-08 03:47:41 UTC
+++ tests/test_smoke.py
@@ -0,0 +1,3 @@
+def test_import():
+    import mat4py
+    from mat4py import loadmat, savemat
