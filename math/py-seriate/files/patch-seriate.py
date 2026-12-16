Description: Accept or-tools >= 7 (the 7.x routing API still exists in 9.x).
Issue ID: none
Changeset: none
TODO: Upstream is dead (src-d is defunct, no commits since 2019-11); keep
  locally.

--- seriate.py.orig	2019-11-06 22:15:54 UTC
+++ seriate.py
@@ -10,9 +10,11 @@ ortools6 = Version("6.0.0") <= ortools_version < Versi
 __version__ = "1.0.1"
 ortools_version = Version(ortools.__version__)
 ortools6 = Version("6.0.0") <= ortools_version < Version("7")
-ortools7 = Version("7.0.0") <= ortools_version < Version("8")
+# Current or-tools (9.x) still has the 7.x routing API (RoutingIndexManager);
+# upstream capped it at < 8 only because 8 did not exist yet.
+ortools7 = Version("7.0.0") <= ortools_version
 if not ortools6 and not ortools7:
-    raise ImportError("No valid version of ortools installed. Please install ortools 6 or 7.")
+    raise ImportError("No valid version of ortools installed. Please install ortools 6 or newer.")
 
 
 class IncompleteSolutionError(Exception):
