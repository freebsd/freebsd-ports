--- torch/_inductor/kernel/mm.py.orig	2026-12-17 17:13:15 UTC
+++ torch/_inductor/kernel/mm.py
@@ -99,7 +99,7 @@ try:
 
     triton_version = TorchVersion(triton.__version__)
     has_triton = True
-except ImportError:
+except (ImportError, AttributeError):
     triton_version = TorchVersion("0.0.0")
     has_triton = False
 
