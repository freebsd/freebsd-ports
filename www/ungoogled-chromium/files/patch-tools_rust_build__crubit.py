--- tools/rust/build_crubit.py.orig	2026-12-02 00:03:03 UTC
+++ tools/rust/build_crubit.py
@@ -118,7 +118,7 @@ IS_MAC = sys.platform == 'darwin'
 
 IS_WIN = sys.platform == 'win32'
 IS_MAC = sys.platform == 'darwin'
-IS_LINUX = sys.platform.startswith('linux')
+IS_LINUX = sys.platform.startswith(("linux","openbsd","freebsd")):
 
 
 def GetCrubitCxxFlags():
