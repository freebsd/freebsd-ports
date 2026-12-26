Fix command name for non-default Python versions

If py-maturin is built for a non-default flavor (e.g., 'make FLAVOR=py313'),
the port installs "bin/maturin-3.13" and does not install "bin/maturin" which
is normal and expected.

The "site-packages/maturin/__init__.py" file, however, explicitly defines the
command to use as 'maturin'.

--- maturin/__init__.py.orig	2026-12-26 16:00:46 UTC
+++ maturin/__init__.py
@@ -126,11 +126,11 @@ def _find_maturin_executable() -> str:
     So prefer the script recorded by this package's own distribution, then `PATH`, and
     only then the active scheme's scripts directory (e.g. a non-activated virtualenv).
     """
-    exe_name = "maturin.exe" if sys.platform == "win32" else "maturin"
+    exe_name = "maturin-%%PYTHON_VER%%"
     candidate = _find_maturin_script_in_distribution(exe_name)
     if candidate:
         return candidate
-    on_path = shutil.which("maturin")
+    on_path = shutil.which("maturin-%%PYTHON_VER%%")
     if on_path:
         return on_path
     scripts_dir = sysconfig.get_path("scripts")
@@ -138,7 +138,7 @@ def _find_maturin_executable() -> str:
         candidate = os.path.join(scripts_dir, exe_name)
         if os.path.isfile(candidate):
             return candidate
-    return "maturin"
+    return "maturin-%%PYTHON_VER%%"
 
 
 def get_config() -> dict[str, Any]:
