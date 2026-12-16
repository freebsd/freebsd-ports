Description: Use importlib.util.find_spec() instead of pkgutil.find_loader(),
  removed in Python 3.14.
Issue ID: none
Changeset: none
TODO: Submit upstream; drop once a release includes the fix.

--- mmengine/utils/dl_utils/misc.py.orig	2025-03-04 12:20:27 UTC
+++ mmengine/utils/dl_utils/misc.py
@@ -1,5 +1,5 @@
 # Copyright (c) OpenMMLab. All rights reserved.
-import pkgutil
+import importlib.util
 from typing import Optional, Tuple, Union
 
 import numpy as np
@@ -106,5 +106,5 @@ def mmcv_full_available() -> bool:
         import mmcv  # noqa: F401
     except ImportError:
         return False
-    ext_loader = pkgutil.find_loader('mmcv._ext')
+    ext_loader = getattr(importlib.util.find_spec('mmcv._ext'), 'loader', None)
     return ext_loader is not None
