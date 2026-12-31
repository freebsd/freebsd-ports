--- hermes_cli/gateway.py.orig	2026-12-31 10:47:18 UTC
+++ hermes_cli/gateway.py
@@ -3729,6 +3729,34 @@ def systemd_status(deep: bool = False, system: bool = 
 
 
 # =============================================================================
+# FreeBSD rc.d service (port-installed hermes_gateway script)
+# =============================================================================
+
+
+from hermes_cli.gateway_freebsd import (  # noqa: E402,F401 — facade re-exports; tests patch here
+    FREEBSD_RC_SCRIPT_NAME,
+    FREEBSD_RC_SCRIPT_PATH,
+    FREEBSD_RC_VAR,
+    is_freebsd,
+    _freebsd_is_root,
+    _freebsd_privilege_escalator,
+    freebsd_rc_present,
+    supports_freebsd_rc,
+    _freebsd_run_as_root,
+    freebsd_rc_enabled,
+    freebsd_rc_running,
+    freebsd_rc_installed,
+    freebsd_rc_service_home,
+    freebsd_rc_install,
+    freebsd_rc_uninstall,
+    freebsd_rc_start,
+    freebsd_rc_stop,
+    freebsd_rc_restart,
+    freebsd_rc_status,
+)
+
+
+# =============================================================================
 # Launchd (macOS)
 # =============================================================================
 
@@ -4600,6 +4628,8 @@ def _is_service_running() -> bool:
     """Check if the gateway service is currently running."""
     if supports_systemd_services():
         return _systemd_unit_is_active(False) or _systemd_unit_is_active(True)
+    if freebsd_rc_installed():
+        return freebsd_rc_running()
     if is_macos() and get_launchd_plist_path().exists():
         try:
             return _launchd_service_registered(get_launchd_label(), timeout=10)
@@ -4620,6 +4650,8 @@ def _service_backend(*, windows: bool = True) -> str |
     predicate order every subcommand routes on. ``windows=False`` never probes ``is_windows()``."""
     if supports_systemd_services():
         return "systemd"
+    if supports_freebsd_rc():
+        return "freebsd_rc"
     if is_macos():
         return "launchd"
     if windows and is_windows():
@@ -4633,6 +4665,8 @@ def _service_call(backend: str, verb: str, system: boo
     Each systemd/launchd verb refuses a definition pinning another HERMES_HOME itself."""
     if backend == "windows":
         return getattr(_gw_windows(), verb)()
+    if backend == "freebsd_rc":
+        return globals()[f"freebsd_rc_{verb}"]()
     if backend == "launchd":
         return globals()[f"launchd_{verb}"]()
     fn = globals()[f"systemd_{verb}"]
@@ -4789,6 +4823,8 @@ def _installed_service_kind_for(windows) -> str | None
     (a thunk so it runs last, like every caller's original ladder), else None."""
     if _systemd_unit_installed():
         return "systemd"
+    if freebsd_rc_installed():
+        return "freebsd_rc"
     if is_macos() and get_launchd_plist_path().exists():
         return "launchd"
     return "windows" if windows() else None
@@ -5014,6 +5050,11 @@ def _cmd_install(args):
         if refuses_container_user_scope_install(system):
             sys.exit(1)
         _install_systemd_from_cli(args, force=force, system=system, run_as_user=run_as_user)
+    elif backend == "freebsd_rc":
+        if not freebsd_rc_install(force=getattr(args, "force_unit_path", False), run_as_user=run_as_user):
+            sys.exit(1)
+        if getattr(args, "start_now", None) is not False:
+            freebsd_rc_start()
     elif backend == "launchd":
         launchd_install(force, start_now=getattr(args, "start_now", None) is not False,
                         force_unit_path=getattr(args, "force_unit_path", False),
