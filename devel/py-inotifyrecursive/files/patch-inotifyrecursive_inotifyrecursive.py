--- inotifyrecursive/inotifyrecursive.py.orig	2026-12-31 14:03:15 UTC
+++ inotifyrecursive/inotifyrecursive.py
@@ -76,7 +76,7 @@ class INotify(inotify_simple.INotify):
             if filter != None and not filter(name, parent, True):
                 logging.debug("Name has been filtered, not adding watch: %s" % name)
                 return
-            wd = inotify_simple.INotify.add_watch(self, path, mask | flags.IGNORED | flags.CREATE | flags.MOVED_FROM | flags.MOVED_TO)
+            wd = inotify_simple.INotify.add_watch(self, path, mask | flags.CREATE | flags.MOVED_FROM | flags.MOVED_TO)
             logging.debug("Added watch %d" % wd)
             if parent == -1:
                 name = path
