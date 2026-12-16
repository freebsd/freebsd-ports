Description: Check the PNG signature directly instead of using imghdr, which
  was removed in Python 3.13.
Issue ID: none
Changeset: none (fixed on the upstream develop branch, which drops imghdr)
TODO: Drop when updating to 0.97 or later (needs python-magic instead).

--- lib/autokey/scripting/highlevel.py.orig	2022-06-05 23:28:30 UTC
+++ lib/autokey/scripting/highlevel.py
@@ -6,7 +6,6 @@ import time
 import os
 import subprocess
 import tempfile
-import imghdr
 import struct
 
 
@@ -72,9 +71,9 @@ def get_png_dim(filepath: str) -> int:
     @returns: (width, height).
     @raise Exception: Raised if the file is not a png
     """
-    if not imghdr.what(filepath) == 'png':
-        raise Exception("not PNG")
     head = open(filepath, 'rb').read(24)
+    if not head.startswith(b'\x89PNG\r\n\x1a\n'):
+        raise Exception("not PNG")
     return struct.unpack('!II', head[16:24])
 
 
