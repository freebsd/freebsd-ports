Description: Use the lowercase project name, so the wheel and its
  dist-info are named dshell as the ports framework expects for
  USE_PYTHON=pep517 (setuptools 63 keeps the case of the name).  The
  normalized project name is unchanged.
Issue ID: none
Changeset: none
TODO: FreeBSD-specific (ports framework naming), not for upstream.

--- setup.py.orig	2026-11-09 16:16:42 UTC
+++ setup.py
@@ -1,8 +1,8 @@ setup(
 from setuptools import find_packages, setup
 
 setup(
-    name="Dshell",
-    version="3.2.3",
+    name="dshell",
+    version="3.2.4",
     author="USArmyResearchLab",
     description="An extensible network forensic analysis framework",
     url="https://github.com/USArmyResearchLab/Dshell",
