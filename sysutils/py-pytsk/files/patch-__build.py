--- _build.py.orig	2026-05-19 15:22:43 UTC
+++ _build.py
@@ -23,7 +23,10 @@ from setuptools._distutils import log
 from setuptools import Extension
 from setuptools import errors
 from setuptools._distutils import log
-from setuptools._distutils._modified import newer_group
+try:
+    from setuptools._distutils._modified import newer_group
+except ImportError:
+    from setuptools._distutils.dep_util import newer_group
 from setuptools._distutils.ccompiler import new_compiler
 from setuptools.command.build_ext import build_ext
 
