--- setup.py.orig	2026-11-27 14:04:48 UTC
+++ setup.py
@@ -90,7 +90,7 @@ class build_PyWCSTools_ext(build_ext):
 
         build_ext.build_extensions(self)
 
-setup(name='astLib',
+setup(name='astlib',
     packages=['astLib', 'PyWCSTools'],
     package_data={'astLib': ['data/*']},
     cmdclass={"build_ext": build_PyWCSTools_ext},
