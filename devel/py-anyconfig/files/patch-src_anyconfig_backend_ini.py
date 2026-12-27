Use ConfigParser instead of SafeConfigParser, the deprecated alias for it
that Python 3.12 removed. Without this, loading any INI file fails.

--- src/anyconfig/backend/ini.py.orig	2019-04-29 14:01:08 UTC
+++ src/anyconfig/backend/ini.py
@@ -110,13 +110,13 @@
     kwargs_1 = filter_options(("filename", ), kwargs)
 
     try:
-        parser = configparser.SafeConfigParser(**kwargs_0)
+        parser = configparser.ConfigParser(**kwargs_0)
     except TypeError:
         # .. note::
         #    It seems ConfigParser.*ConfigParser in python 2.6 does not support
         #    'allow_no_value' option parameter, and TypeError will be thrown.
         kwargs_0 = filter_options(("defaults", "dict_type"), kwargs)
-        parser = configparser.SafeConfigParser(**kwargs_0)
+        parser = configparser.ConfigParser(**kwargs_0)
 
     return (kwargs_1, parser)
 
