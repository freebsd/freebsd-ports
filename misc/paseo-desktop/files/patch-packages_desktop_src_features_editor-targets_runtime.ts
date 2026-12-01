Find the editor icons in %%DATADIR%%.

--- packages/desktop/src/features/editor-targets/runtime.ts.orig	2026-11-30 11:45:35 UTC
+++ packages/desktop/src/features/editor-targets/runtime.ts
@@ -139,7 +139,7 @@ function iconPath(fileName: string): string {
 
 function iconPath(fileName: string): string {
   if (app.isPackaged) {
-    return path.join(process.resourcesPath, "editor-target-icons", fileName);
+    return path.join("%%DATADIR%%", "editor-target-icons", fileName);
   }
   return path.resolve(__dirname, "../../../assets/editor-targets", fileName);
 }
