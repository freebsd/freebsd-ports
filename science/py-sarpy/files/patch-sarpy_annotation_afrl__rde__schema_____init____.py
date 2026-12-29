Find the schema file next to the module instead of through pkg_resources,
which needs setuptools at run time and is gone in setuptools 82.
Upstream PR: https://github.com/ngageoint/sarpy/pull/650

--- sarpy/annotation/afrl_rde_schema/__init__.py.orig	2026-09-18 19:22:12 UTC
+++ sarpy/annotation/afrl_rde_schema/__init__.py
@@ -4,9 +4,11 @@ __classification__ = 'UNCLASSIFIED'
 
 __classification__ = 'UNCLASSIFIED'
 
-import pkg_resources
+import os
 
+_the_directory = os.path.split(__file__)[0]
 
+
 def get_schema_path(version='1.0.0'):
     """
     Location of AFRL/RDE schema file.
@@ -18,7 +20,6 @@ def get_schema_path(version='1.0.0'):
     """
 
     if version == '1.0.0':
-        return pkg_resources.resource_filename(
-            'sarpy.annotation.afrl_rde_schema', 'afrl_rde_schema_v1.0.0_2022-02-15.xsd')
+        return os.path.join(_the_directory, 'afrl_rde_schema_v1.0.0_2022-02-15.xsd')
     else:
         raise ValueError('Got unrecognized version {}'.format(version))
