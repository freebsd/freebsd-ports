Description: Drop the or-tools <8 cap from install_requires, matching the
  relaxed runtime check in seriate.py (or-tools 9.x keeps the 7.x routing
  API).
Issue ID: none
Changeset: none
TODO: Upstream is inactive (last push 2023-10); submit there, drop once a
  release includes it.

--- setup.py.orig	2019-11-06 22:15:54 UTC
+++ setup.py
@@ -20,7 +20,7 @@ setup(
     download_url="https://github.com/src-d/seriate",
     py_modules=["seriate"],
     keywords=["seriation"],
-    install_requires=["numpy>=1.0", "ortools>=6.7.4973,<8", "packaging>=16.0"],
+    install_requires=["numpy>=1.0", "ortools>=6.7.4973", "packaging>=16.0"],
     tests_require=["scipy>=1.0"],
     package_data={"": ["LICENSE.md", "README.md", "requirements.txt"]},
     classifiers=[
