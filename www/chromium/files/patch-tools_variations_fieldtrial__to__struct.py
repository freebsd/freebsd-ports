--- tools/variations/fieldtrial_to_struct.py.orig	2026-12-22 13:31:19 UTC
+++ tools/variations/fieldtrial_to_struct.py
@@ -32,6 +32,8 @@ _platforms = [
   'linux',
   'mac',
   'windows',
+  'openbsd',
+  'freebsd',
 ]
 
 _form_factors = [
