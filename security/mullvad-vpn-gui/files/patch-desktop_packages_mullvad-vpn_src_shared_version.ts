--- desktop/packages/mullvad-vpn/src/shared/version.ts.orig	2026-11-13 00:00:00 UTC
+++ desktop/packages/mullvad-vpn/src/shared/version.ts
@@ -5,9 +5,6 @@
   switch (process.platform ?? window.env.platform) {
     case 'win32':
       url += 'windows/';
-      break;
-    case 'linux':
-      url += 'linux/';
       break;
     case 'darwin':
       url += 'macos/';
