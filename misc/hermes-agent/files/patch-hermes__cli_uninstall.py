--- hermes_cli/uninstall.py.orig	2026-12-31 10:47:18 UTC
+++ hermes_cli/uninstall.py
@@ -338,6 +338,15 @@ def _remove_launchd_gateway() -> bool:
     return bool(plists)
 
 
+def _remove_freebsd_gateway() -> bool:
+    """FreeBSD: disable the rcvar via freebsd_rc_uninstall (delegates to sysrc/service).
+    The rc.d script itself is pkg-owned and is removed by `pkg delete hermes-agent`."""
+    from hermes_cli.gateway import supports_freebsd_rc, freebsd_rc_installed, freebsd_rc_uninstall
+    if not (supports_freebsd_rc() and freebsd_rc_installed()):
+        return False
+    return freebsd_rc_uninstall()
+
+
 def _remove_windows_gateway() -> bool:
     """Windows: uninstall Scheduled Task + Startup-folder entry via ``gateway_windows`` (it owns
     schtasks /Delete, the .cmd unlink and stopping the detached pythonw gateway)."""
@@ -364,6 +373,7 @@ _GATEWAY_SERVICE_REMOVERS = {
 _GATEWAY_SERVICE_REMOVERS = {
     "Linux": (_remove_systemd_gateway, "Could not check systemd gateway services"),
     "Darwin": (_remove_launchd_gateway, "Could not remove launchd gateway service"),
+    "FreeBSD": (_remove_freebsd_gateway, "Could not remove FreeBSD gateway service"),
     "Windows": (_remove_windows_gateway, "Could not check Windows gateway service")}
 
 # Windows helpers. install.ps1 leaves four things no rc file covers: User-scope env vars
