--- pm/install.py.orig	2026-12-24 19:30:34 UTC
+++ pm/install.py
@@ -215,7 +215,10 @@ def lazy_installs_allowed() -> bool:
         # The normal loader falls back to defaults on invalid YAML. A broken
         # security policy must not grant permission to acquire dependencies.
         require_readable_config_before_write()
-        return cfg_get(load_config_readonly(), "security", "allow_lazy_installs", default=True) is True
+        # FreeBSD packages own their deps; users can still opt in.
+        import sys
+        _default = not sys.platform.startswith("freebsd")
+        return cfg_get(load_config_readonly(), "security", "allow_lazy_installs", default=_default) is True
     except Exception:
         return False
 
