--- src/scheduler/JobScheduler.py.orig	2026-12-07 18:11:13 UTC
+++ src/scheduler/JobScheduler.py
@@ -223,9 +223,9 @@ class JobScheduler(ApiCaller):
         jobs = {}
         plugin_files = []
         plugin_dirs = [
-            os.path.join(os.sep, "usr", "share", "bunkerweb", "core", "*", "plugin.json"),
-            os.path.join(os.sep, "etc", "bunkerweb", "plugins", "*", "plugin.json"),
-            os.path.join(os.sep, "etc", "bunkerweb", "pro", "plugins", "*", "plugin.json"),
+            os.path.join(os.sep, "usr", "local", "share", "bunkerweb", "common", "core", "*", "plugin.json"),
+            os.path.join(os.sep, "usr", "local", "etc", "bunkerweb", "plugins", "*", "plugin.json"),
+            os.path.join(os.sep, "usr", "local", "etc", "bunkerweb", "pro", "plugins", "*", "plugin.json"),
         ]
 
         for pattern in plugin_dirs:
