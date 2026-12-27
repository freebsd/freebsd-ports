Description: Make asyncore (removed in Python 3.12) optional; only
  AsyncNotifier needs it.
Issue ID: none
Changeset: none
TODO: Upstream is dead (no commits or releases since 2015-06); keep locally.

--- python3/pyinotify.py.orig	2015-06-04 15:34:41 UTC
+++ python3/pyinotify.py
@@ -68,7 +68,6 @@ import re
 from datetime import datetime, timedelta
 import time
 import re
-import asyncore
 import glob
 import locale
 import subprocess
@@ -79,6 +78,20 @@ try:
     pass  # Will fail on Python 2.4 which has reduce() builtin anyway.
 
 try:
+    import asyncore
+    _file_dispatcher = asyncore.file_dispatcher
+except ImportError:
+    # asyncore was removed in Python 3.12; only AsyncNotifier needs it
+    # (install pyasyncore to keep using AsyncNotifier).
+    asyncore = None
+
+    class _file_dispatcher(object):
+        def __init__(self, *args, **kwargs):
+            raise ImportError("AsyncNotifier requires the asyncore module, "
+                              "which was removed in Python 3.12; install "
+                              "pyasyncore to use it")
+
+try:
     import ctypes
     import ctypes.util
 except ImportError:
@@ -1491,7 +1504,7 @@ class ThreadedNotifier(threading.Thread, Notifier):
         self.loop()
 
 
-class AsyncNotifier(asyncore.file_dispatcher, Notifier):
+class AsyncNotifier(_file_dispatcher, Notifier):
     """
     This notifier inherits from asyncore.file_dispatcher in order to be able to
     use pyinotify along with the asyncore framework.
@@ -1507,7 +1520,7 @@ class AsyncNotifier(asyncore.file_dispatcher, Notifier
         """
         Notifier.__init__(self, watch_manager, default_proc_fun, read_freq,
                           threshold, timeout)
-        asyncore.file_dispatcher.__init__(self, self._fd, channel_map)
+        _file_dispatcher.__init__(self, self._fd, channel_map)
 
     def handle_read(self):
         """
