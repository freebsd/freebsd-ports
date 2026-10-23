Description: Accept mmcv 2.2.0 (raise the cap to 2.3.0).
Issue ID: none
Changeset: none
TODO: Version cap for the ports tree; keep until upstream raises it.

--- mmdet/__init__.py.orig	2024-01-05 06:24:26 UTC
+++ mmdet/__init__.py
@@ -6,7 +6,7 @@ from mmengine.utils import digit_version
 from .version import __version__, version_info
 
 mmcv_minimum_version = '2.0.0rc4'
-mmcv_maximum_version = '2.2.0'
+mmcv_maximum_version = '2.3.0'
 mmcv_version = digit_version(mmcv.__version__)
 
 mmengine_minimum_version = '0.7.1'
