-- disable binaryen version checking

--- tools/building.py.orig	2026-12-08 19:16:56 UTC
+++ tools/building.py
@@ -1242,7 +1242,7 @@ def check_binaryen(bindir):
   except (IndexError, ValueError):
     exit_with_error(f'error parsing binaryen version ({output}). Please check your binaryen installation')
 
-  if version == EXPECTED_BINARYEN_VERSION:
+  if True:
     return True
   # When running in CI environment we also silently allow the next major
   # version of binaryen here so that new versions of binaryen can be rolled in
