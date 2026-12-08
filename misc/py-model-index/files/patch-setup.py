Description: Avoid importing the package and missing requirements.txt at build
  time, and do not install the tests directory.  The sdist does not ship
  requirements.txt, so use a static list and read the version directly from
  version.py.
Issue ID: none
Changeset: none
TODO: Submit upstream.

--- setup.py.orig	2026-12-08 03:44:19 UTC
+++ setup.py
@@ -1,6 +1,10 @@ from setuptools import setup, find_packages
 from setuptools import setup, find_packages
-from modelindex import __version__
 
+with open('modelindex/version.py') as f:
+    ns = {}
+    exec(compile(f.read(), 'modelindex/version.py', 'exec'), ns)
+    __version__ = ns['__version__']
+
 name = "model-index"
 author = "Robert Stojnic"
 author_email = "hello@paperswithcode.com"
@@ -20,8 +24,8 @@ setup(
     url=url,
     platforms=["Windows", "POSIX", "MacOSX"],
     license="MIT",
-    packages=find_packages(),
-    install_requires=open("requirements.txt").read().splitlines(),
+    packages=find_packages(exclude=('tests', 'tests.*')),
+    install_requires=["pyyaml", "markdown", "ordered-set", "click"],
     entry_points="""
         [console_scripts]
         mi=modelindex.__main__:cli
