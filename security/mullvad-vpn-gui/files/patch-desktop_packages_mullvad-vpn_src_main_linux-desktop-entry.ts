--- desktop/packages/mullvad-vpn/src/main/linux-desktop-entry.ts.orig	2026-12-27 00:00:00 UTC
+++ desktop/packages/mullvad-vpn/src/main/linux-desktop-entry.ts
@@ -244,7 +244,7 @@ function getIconDirectories() {
 
   const xdgDataDirs = getXdgDataDirs().map((dir) => path.join(dir, 'icons'));
   directories.push(...xdgDataDirs);
-  directories.push('/usr/share/pixmaps');
+  directories.push('%%LOCALBASE%%/share/pixmaps');
 
   return directories;
 }
