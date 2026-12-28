--- desktop/packages/mullvad-vpn/src/main/linux-split-tunneling.ts.orig	2026-12-27 00:00:00 UTC
+++ desktop/packages/mullvad-vpn/src/main/linux-split-tunneling.ts
@@ -18,6 +18,7 @@ const PROBLEMATIC_APPLICATIONS = {
 const PROBLEMATIC_APPLICATIONS = {
   launchingInExistingProcess: [
     'brave-browser-stable',
+    'chrome',
     'chromium-browser',
     'firefox',
     'firefox-esr',
