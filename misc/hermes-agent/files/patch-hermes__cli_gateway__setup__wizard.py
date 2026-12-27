--- hermes_cli/gateway_setup_wizard.py.orig	2026-12-24 19:30:34 UTC
+++ hermes_cli/gateway_setup_wizard.py
@@ -459,7 +459,7 @@ _WIZARD_BANNER = (
 )
 
 
-_WIZARD_BACKEND_LABELS = {"systemd": "systemd", "launchd": "launchd", "windows": "Scheduled Task"}
+_WIZARD_BACKEND_LABELS = {"systemd": "systemd", "freebsd_rc": "rc.d", "launchd": "launchd", "windows": "Scheduled Task"}
 
 
 # Post-setup guidance when no service backend applies, keyed by the fallthrough reason.
