This file shall be removed once we install a new enough setuptools as our default version.

--- src/borg/helpers/msgpack.py.orig	2026-07-18 15:39:20 UTC
+++ src/borg/helpers/msgpack.py
@@ -145,7 +145,7 @@ def is_supported_msgpack():
     version_check = os.environ.get('BORG_MSGPACK_VERSION_CHECK', 'yes').strip().lower()
 
     return version_check == 'no' or (
-        (1, 0, 3) <= msgpack.version[:3] <= (1, 2, 1) and
+        (1, 0, 3) <= msgpack.version[:3] <= (1, 2, 4) and
         msgpack.version not in []
     )
 
