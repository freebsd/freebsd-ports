Description: Accept mmcv 2.2.0 (raise the cap to 2.3.0).
Issue ID: none
Changeset: none
TODO: Version cap for the ports tree; keep until upstream raises it.

--- mmseg/__init__.py.orig	2023-12-14 05:04:37 UTC
+++ mmseg/__init__.py
@@ -8,7 +8,7 @@ from packaging.version import parse
 from .version import __version__, version_info
 
 MMCV_MIN = '2.0.0rc4'
-MMCV_MAX = '2.2.0'
+MMCV_MAX = '2.3.0'
 MMENGINE_MIN = '0.5.0'
 MMENGINE_MAX = '1.0.0'
 
