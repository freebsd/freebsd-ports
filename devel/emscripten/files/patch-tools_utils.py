-- allow EMSCRIPTEN_ROOT environment variable to override __rootpath__

--- tools/utils.py.orig	2026-12-08 19:20:15 UTC
+++ tools/utils.py
@@ -21,7 +21,7 @@ from . import diagnostics
 
 from . import diagnostics
 
-__rootpath__ = os.path.abspath(os.path.dirname(os.path.dirname(__file__)))
+__rootpath__ = os.environ.get('EMSCRIPTEN_ROOT') or os.path.abspath(os.path.dirname(os.path.dirname(__file__)))
 WINDOWS = sys.platform.startswith('win')
 MACOS = sys.platform == 'darwin'
 LINUX = sys.platform.startswith('linux')
