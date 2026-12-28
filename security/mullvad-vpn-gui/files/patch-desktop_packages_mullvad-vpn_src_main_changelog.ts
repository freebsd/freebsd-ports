--- desktop/packages/mullvad-vpn/src/main/changelog.ts.orig	2026-11-13 00:00:00 UTC
+++ desktop/packages/mullvad-vpn/src/main/changelog.ts
@@ -62,5 +62,5 @@
     }
   });
 
-  return platforms.includes(process.platform);
+  return platforms.includes('freebsd');
 }
