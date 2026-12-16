Description: Do not require distutils in collect_env(). distutils was
  removed in Python 3.12 and is only importable when setuptools provides it,
  so Runner construction (Runner._log_env()) and BaseStrategy.collect_env()
  failed without setuptools.
Issue ID: none
Changeset: none
TODO: Submit upstream; drop once a release includes the fix.

--- mmengine/utils/dl_utils/collect_env.py.orig	2025-03-04 12:20:27 UTC
+++ mmengine/utils/dl_utils/collect_env.py
@@ -51,7 +51,12 @@ def collect_env():
             - OpenCV (optional): OpenCV version.
             - MMENGINE: MMENGINE version.
     """
-    from distutils import errors
+    try:
+        from distutils.errors import DistutilsPlatformError
+    except ImportError:
+        # distutils was removed in Python 3.12; it is only available when
+        # setuptools provides it.
+        DistutilsPlatformError = ImportError
 
     env_info = OrderedDict()
     env_info['sys.platform'] = sys.platform
@@ -140,7 +145,8 @@ def collect_env():
                 sys.stdout.fileno()) or locale.getpreferredencoding()
             env_info['MSVC'] = cc.decode(encoding).partition('\n')[0].strip()
             env_info['GCC'] = 'n/a'
-    except (subprocess.CalledProcessError, errors.DistutilsPlatformError):
+    except (subprocess.CalledProcessError, ImportError,
+            DistutilsPlatformError):
         env_info['GCC'] = 'n/a'
     except io.UnsupportedOperation as e:
         # JupyterLab on Windows changes sys.stdout, which has no `fileno` attr
