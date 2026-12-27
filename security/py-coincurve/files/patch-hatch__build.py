--- hatch_build.py.orig
+++ hatch_build.py
@@ -28,7 +28,7 @@
         build_data["force_include"][cffi_shared_lib] = relative_path
 
         dist = distribution("cffi")
-        license_files = [f for f in dist.files if f.name == "LICENSE" and f.parent.name.endswith(".dist-info")]
+        license_files = [f for f in dist.files or [] if f.name == "LICENSE" and f.parts[0].endswith(".dist-info")]
         if len(license_files) != 1:
             message = f"Expected exactly one LICENSE file in cffi distribution, got {len(license_files)}"
             raise RuntimeError(message)
