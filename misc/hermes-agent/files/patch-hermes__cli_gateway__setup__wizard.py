--- hermes_cli/gateway_setup_wizard.py.orig	2026-11-28 01:48:48 UTC
+++ hermes_cli/gateway_setup_wizard.py
@@ -452,7 +452,7 @@ _WIZARD_BANNER = (
 )
 
 
-_WIZARD_BACKEND_LABELS = {"systemd": "systemd", "launchd": "launchd", "windows": "Scheduled Task"}
+_WIZARD_BACKEND_LABELS = {"systemd": "systemd", "freebsd_rc": "rc.d", "launchd": "launchd", "windows": "Scheduled Task"}
 
 
 # Post-setup guidance when no service backend applies, keyed by the fallthrough reason.
