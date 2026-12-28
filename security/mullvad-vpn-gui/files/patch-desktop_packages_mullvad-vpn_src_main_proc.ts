--- desktop/packages/mullvad-vpn/src/main/proc.ts.orig	2026-11-13 00:00:00 UTC
+++ desktop/packages/mullvad-vpn/src/main/proc.ts
@@ -11,7 +11,7 @@
       path.resolve(path.join(import.meta.dirname, '../../../../target/debug'))
     );
   } else {
-    return process.resourcesPath;
+    return '%%LOCALBASE%%/bin';
   }
 }
 
