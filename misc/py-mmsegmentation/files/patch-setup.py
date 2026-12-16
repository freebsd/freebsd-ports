Description: Execute the version file in an explicit namespace (locals() no
  longer sees exec() results on Python 3.13, PEP 667) and do not install the
  tests package.
Issue ID: none
Changeset: none
TODO: Submit upstream; drop once a release includes the fix.

--- setup.py.orig	2023-12-14 05:04:37 UTC
+++ setup.py
@@ -18,9 +18,10 @@ version_file = 'mmseg/version.py'
 
 
 def get_version():
+    ns = {}
     with open(version_file) as f:
-        exec(compile(f.read(), version_file, 'exec'))
-    return locals()['__version__']
+        exec(compile(f.read(), version_file, 'exec'), ns)
+    return ns['__version__']
 
 
 def parse_requirements(fname='requirements.txt', with_version=True):
@@ -176,7 +177,7 @@ if __name__ == '__main__':
         author_email='openmmlab@gmail.com',
         keywords='computer vision, semantic segmentation',
         url='https://github.com/open-mmlab/mmsegmentation',
-        packages=find_packages(exclude=('configs', 'tools', 'demo')),
+        packages=find_packages(exclude=('configs', 'tools', 'demo', 'tests', 'tests.*')),
         include_package_data=True,
         classifiers=[
             'Development Status :: 4 - Beta',
