--- setup.py.orig	2026-12-23 19:01:18 UTC
+++ setup.py
@@ -29,7 +29,7 @@ extras_require = {
 ]
 
 extras_require = {
-    'crt': ['awscrt==0.38.3'],
+    'crt': ['awscrt>=0.38.3'],
 }
 
 setup(
