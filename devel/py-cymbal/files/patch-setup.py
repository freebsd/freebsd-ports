Description: Exclude the tests directory from find_packages(), so no top-level
  'tests' package is installed.
Issue ID: none
Changeset: none
TODO: Upstream is dead (no commits since 2016); keep locally.

--- setup.py.orig	2026-10-12 13:35:58 UTC
+++ setup.py
@@ -19,7 +19,7 @@ setup(
     maintainer_email = "walker.ab@gmail.com",
     url          = "http://github.com/AndrewWalker/cymbal",
     license      = "MIT",
-    packages     = find_packages(), 
+    packages     = find_packages(exclude=["tests", "tests.*"]),
     classifiers  = [
         'Development Status :: 2 - Pre-Alpha',
         'Intended Audience :: Developers',
