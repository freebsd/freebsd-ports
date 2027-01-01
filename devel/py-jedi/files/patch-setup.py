--- setup.py.orig
+++ setup.py
@@ -1,8 +1,6 @@
 #!/usr/bin/env python
-from typing import cast
-
 from setuptools import setup, find_packages
-from setuptools.depends import get_module_constant
+import re
 
 import os
 
@@ -10,7 +8,17 @@
 __AUTHOR_EMAIL__ = 'davidhalter88@gmail.com'
 
 # Get the version from within jedi. It's defined in exactly one place now.
-version = cast(str, get_module_constant("jedi", "__version__"))
+# Upstream reads it with setuptools.depends.get_module_constant(), which
+# disassembles jedi/__init__.py using CPython opcode numbers hardcoded
+# for Python 3.12 and older (STORE_NAME=90, STORE_GLOBAL=97,
+# LOAD_CONST=100). Python 3.13 renumbered the opcode table, so on 3.13+
+# it returns None and the wheel is built as jedi-0.0.0. Read the version
+# directly instead.
+version = re.search(
+    r"^__version__\s*=\s*'([^']+)'",
+    open("jedi/__init__.py", encoding="utf-8").read(),
+    re.MULTILINE,
+).group(1)
 
 readme = open('README.rst').read() + '\n\n' + open('CHANGELOG.rst').read()
 
