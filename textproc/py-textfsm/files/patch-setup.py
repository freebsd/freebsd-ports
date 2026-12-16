* Remove "testdata" directory from installation. It is only required for the
  testsuite.

--- setup.py.orig	2026-12-10 23:44:28 UTC
+++ setup.py
@@ -56,6 +56,4 @@ setup(
     ],
     packages=find_packages(include=['textfsm', 'textfsm.*']),
     entry_points={'console_scripts': ['textfsm=textfsm.parser:main']},
-    include_package_data=True,
-    package_data={'textfsm': ['../testdata/*']},
 )
