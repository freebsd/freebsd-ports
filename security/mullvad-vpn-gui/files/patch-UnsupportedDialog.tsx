--- desktop/packages/mullvad-vpn/src/renderer/components/views/split-tunneling/components/linux-settings/components/unsupported-dialog/UnsupportedDialog.tsx.orig	2026-12-27 00:00:00 UTC
+++ desktop/packages/mullvad-vpn/src/renderer/components/views/split-tunneling/components/linux-settings/components/unsupported-dialog/UnsupportedDialog.tsx
@@ -15,7 +15,7 @@ export function UnsupportedDialog() {
     // TRANSLATORS: %(splitTunneling)s - will be replaced with Split tunneling
     messages.pgettext(
       'split-tunneling-view',
-      'To use %(splitTunneling)s, please change to a Linux kernel version that supports cgroup v1.',
+      'To use %(splitTunneling)s, please restart the mullvad_daemon service.',
     ),
     {
       splitTunneling: strings.splitTunneling,
