--- supysonic/config.py.orig	2026-11-30 05:40:20 UTC
+++ supysonic/config.py
@@ -236,7 +236,7 @@ class Config:
     """
 
     common_paths = [
-        "/etc/supysonic",
+        os.path.join(sys.prefix, "etc/supysonic/supysonic.conf"),
         os.path.expanduser("~/.supysonic"),
         os.path.expanduser("~/.config/supysonic/supysonic.conf"),
         "supysonic.conf",
