Description: Exclude tests from find_packages(), so no top-level 'tests'
  package is installed.
Issue ID: none
Changeset: none
TODO: Upstream is dead (no commits since 2023-02, only release 0.0.2); keep
  locally.

--- setup.py.orig	2020-09-05 07:54:08 UTC
+++ setup.py
@@ -18,7 +18,7 @@ setuptools.setup(
     long_description_content_type='text/markdown',
     author=about['__author__'],
     url=about['__url__'],
-    packages=setuptools.find_packages(),
+    packages=setuptools.find_packages(exclude=["tests", "tests.*"]),
     classifiers=[
         "Programming Language :: Python :: 3",
         "License :: OSI Approved :: MIT License",
