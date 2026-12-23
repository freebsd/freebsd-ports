--- tests/test_pytoolconfig.py.orig	2026-12-01 05:15:52 UTC
+++ tests/test_pytoolconfig.py
@@ -178,7 +178,7 @@ def test_global(cwd):
 
 
 def test_global(cwd):
-    if sys.platform != "linux":
+    if not (sys.platform.startswith("linux") | sys.platform.startswith("freebsd")):
         pytest.skip()
     os.environ["XDG_CONFIG_HOME"] = cwd.as_posix()
     config = PyToolConfig("bogus", cwd, NestedModel, global_config=True)
