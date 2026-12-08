--- mmpretrain/models/__init__.py.orig	2026-12-08 03:52:04 UTC
+++ mmpretrain/models/__init__.py
@@ -6,7 +6,10 @@ from .losses import *  # noqa: F401,F403
 from .classifiers import *  # noqa: F401,F403
 from .heads import *  # noqa: F401,F403
 from .losses import *  # noqa: F401,F403
-from .multimodal import *  # noqa: F401,F403
+try:
+    from .multimodal import *  # noqa: F401,F403
+except Exception:
+    pass
 from .necks import *  # noqa: F401,F403
 from .peft import *  # noqa: F401,F403
 from .retrievers import *  # noqa: F401,F403
