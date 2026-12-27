--- torch/utils/_triton.py.orig	2026-12-17 17:13:15 UTC
+++ torch/utils/_triton.py
@@ -47,9 +47,10 @@ def has_triton_package() -> bool:
 def has_triton_package() -> bool:
     try:
         import triton  # noqa: F401
+        import triton.language  # noqa: F401  # Verify it's a real install, not a namespace pkg
 
         return True
-    except ImportError:
+    except (ImportError, AttributeError):
         return False
 
 
