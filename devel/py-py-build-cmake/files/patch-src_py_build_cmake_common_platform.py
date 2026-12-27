--- src/py_build_cmake/common/platform.py.orig	2026-12-16 02:47:05 UTC
+++ src/py_build_cmake/common/platform.py
@@ -29,7 +29,7 @@ logger = logging.getLogger(__name__)
 logger = logging.getLogger(__name__)
 
 
-OSIdentifier = Literal["linux", "windows", "mac", "pyodide"]
+OSIdentifier = Literal["linux", "windows", "mac", "pyodide", "freebsd"]
 WheelTags = Dict[Literal["pyver", "abi", "arch"], List[str]]
 
 
@@ -97,6 +97,7 @@ class BuildPlatformInfo:
             "Linux": "linux",
             "Windows": "windows",
             "Darwin": "mac",
+            "FreeBSD": "freebsd",
         }.get(self.system)
         if not osname:
             msg = f"Unsupported platform: {self.system}"
