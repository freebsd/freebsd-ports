--- tests/unit/botocore/test_compress.py.orig	2026-12-30 19:18:13 UTC
+++ tests/unit/botocore/test_compress.py
@@ -107,11 +107,13 @@ class StaticGzipFile(gzip.GzipFile):
 class StaticGzipFile(gzip.GzipFile):
     def __init__(self, *args, **kwargs):
         kwargs['mtime'] = 1
+        kwargs['compresslevel'] = 9
         super().__init__(*args, **kwargs)
 
 
 def static_compress(*args, **kwargs):
     kwargs['mtime'] = 1
+    kwargs['compresslevel'] = 9
     return gzip.compress(*args, **kwargs)
 
 
