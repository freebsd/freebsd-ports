Run on FreeBSD like on Linux.

Use the Linux desktop name, window class, and show-on-load behavior, and
match the installed .desktop file.  Find the renderer and icon in
%%DATADIR%%.  On a second launch, drop the app directory, which the system
Electron passes on its command line, instead of opening it as a project.

--- packages/desktop/src/main.ts.orig	2026-12-03 14:48:18 UTC
+++ packages/desktop/src/main.ts
@@ -364,9 +364,9 @@ if (electronFlags) {
   log.info("[electron-flags]", electronFlags);
 }
 
-if (process.platform === "linux") {
+if (process.platform === "linux" || process.platform === "freebsd") {
   // Keep the desktop/dock identity independent of the wrapped Electron filename.
-  app.setDesktopName("Paseo.desktop");
+  app.setDesktopName("paseo-desktop.desktop");
   if (!app.commandLine.hasSwitch("class")) app.commandLine.appendSwitch("class", "Paseo");
   log.info("[linux-sandbox]", {
     enabled: !app.commandLine.hasSwitch("no-sandbox"),
@@ -695,7 +695,7 @@ function getAppDistDir(): string {
 
 function getAppDistDir(): string {
   if (app.isPackaged) {
-    return path.join(process.resourcesPath, "app-dist");
+    return path.join("%%DATADIR%%", "app-dist");
   }
 
   return path.resolve(__dirname, "../../app/dist");
@@ -709,7 +709,7 @@ function getWindowIconCandidates(): string[] {
         path.join(process.resourcesPath, "icon.png"),
       ];
     }
-    return [path.join(process.resourcesPath, "icon.png")];
+    return [path.join("%%DATADIR%%", "icon.png")];
   }
   if (process.platform === "win32") {
     return [
@@ -920,7 +920,7 @@ async function createWindow(
   });
 
   showWindowWhenReady(mainWindow, {
-    showOnLoad: process.platform === "linux",
+    showOnLoad: process.platform === "linux" || process.platform === "freebsd",
   });
 
   if (!app.isPackaged) {
@@ -1029,7 +1029,10 @@ function setupSingleInstanceLock(): boolean {
 
     log.info("[open-project] second-instance commandLine:", commandLine);
     const openProjectPath = parseOpenProjectPathFromArgv({
-      argv: commandLine,
+      // The system Electron runs the app from its directory, which this
+      // command line has after the switches Chromium adds: drop it rather
+      // than take it for a project to open.
+      argv: commandLine.filter((arg) => path.resolve(arg) !== app.getAppPath()),
       isDefaultApp: false,
     });
     log.info("[open-project] second-instance openProjectPath:", openProjectPath);
