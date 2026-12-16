Description: Avoid importing the package and missing requirements.txt at build
  time.  The sdist does not ship requirements.txt, so use a static list and
  read the version directly from PKG-INFO.
Issue ID: none
Changeset: none
TODO: Submit upstream.

--- setup.py.orig	2026-12-08 06:11:45 UTC
+++ setup.py
@@ -1,6 +1,11 @@ from setuptools import setup, find_packages
 from setuptools import setup, find_packages
-from version import __version__
 
+with open('PKG-INFO') as f:
+    for line in f:
+        if line.startswith('Version:'):
+            __version__ = line.split(':', 1)[1].strip()
+            break
+
 name = "modelindex"
 author = "Robert Stojnic"
 author_email = "hello@paperswithcode.com"
@@ -21,5 +26,5 @@ setup(
     platforms=["Windows", "POSIX", "MacOSX"],
     license="MIT",
     packages=find_packages(),
-    install_requires=open("requirements.txt").read().splitlines(),
+    install_requires=["model-index"],
 )
