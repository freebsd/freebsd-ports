Leave updates to pkg(8): electron-updater has no FreeBSD target.

--- packages/desktop/src/features/auto-updater.ts.orig	2026-11-30 11:45:35 UTC
+++ packages/desktop/src/features/auto-updater.ts
@@ -392,7 +392,8 @@ const appUpdateService = createAppUpdateService({
 
 const appUpdateService = createAppUpdateService({
   runtime: new ElectronAppUpdateRuntime(),
-  isPackaged: () => app.isPackaged,
+  // FreeBSD: updates come from the package manager, not electron-updater.
+  isPackaged: () => app.isPackaged && process.platform !== "freebsd",
   now: () => Date.now(),
   bucket: async (version) => rolloutBucket(await getStagingUserId(), version),
   pacing: appUpdatePacing,
