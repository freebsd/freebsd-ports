-- Relax the numpy version pin so the port builds with the numpy version
-- available in ports, and disable Intel IPP (IPPICV) because it ships
-- Linux-only prebuilt binaries that cannot be used on FreeBSD.  Also turn
-- off protobuf and libva video-acceleration backends that are not needed
-- for this headless package.

--- setup.py.orig	2026-12-18 07:39:17 UTC
+++ setup.py
@@ -23,8 +23,7 @@ def main():
     build_rolling = get_build_env_var_by_name("rolling")
 
     install_requires = [
-        'numpy<2.0; python_version<"3.9"',
-        'numpy>=2; python_version>="3.9"',
+        'numpy>=1.13.3',
     ]
 
     python_version = sysconfig.get_config_var("py_version_short")
@@ -126,6 +125,9 @@ def main():
             "-DBUILD_PERF_TESTS=OFF",
             "-DBUILD_DOCS=OFF",
             "-DPYTHON3_LIMITED_API=ON",
+            "-DWITH_IPP=OFF",
+            "-DWITH_PROTOBUF=OFF",
+            "-DWITH_VA=OFF",
             "-DBUILD_OPENEXR=ON",
             # Installs the cv2 package layout, see cmake/package
             "-DOPENCV_CMAKE_HOOKS_DIR=%s" % os.path.abspath("cmake/hooks").replace("\\", "/"),
