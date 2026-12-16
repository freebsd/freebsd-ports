--- tools/variations/fieldtrial_to_struct.py.orig	2026-12-02 00:03:02 UTC
+++ tools/variations/fieldtrial_to_struct.py
@@ -32,6 +32,8 @@ _platforms = [
   'linux',
   'mac',
   'windows',
+  'openbsd',
+  'freebsd',
 ]
 
 _form_factors = [
