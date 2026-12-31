--- persistence/sqlite/_state/dbfile.py.orig	2026-12-31 07:23:32 UTC
+++ persistence/sqlite/_state/dbfile.py
@@ -124,7 +124,8 @@ def _chmod_pinned_inode(path: Path, mode: int) -> None
     connections. Platforms without O_PATH (macOS/BSD) use the no-follow chmod,
     which applies to the link itself, never to a swapped-in target.
     """
-    if hasattr(os, "O_PATH"):
+    # FreeBSD close(O_PATH) drops process-wide POSIX locks on the inode.
+    if hasattr(os, "O_PATH") and not sys.platform.startswith("freebsd"):
         # O_PATH|O_NOFOLLOW pins a swapped-in symlink itself instead of failing.
         fd = os.open(path, os.O_PATH | os.O_NOFOLLOW | os.O_CLOEXEC)
         try:
