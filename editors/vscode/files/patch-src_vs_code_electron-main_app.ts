--- src/vs/code/electron-main/app.ts.orig	2026-12-15 06:14:44 UTC
+++ src/vs/code/electron-main/app.ts
@@ -1243,6 +1243,7 @@ export class CodeApplication extends Disposable {
 				break;
 
 			case 'linux':
+			case 'freebsd':
 				if (isLinuxSnap) {
 					services.set(IUpdateService, new SyncDescriptor(SnapUpdateService, [process.env['SNAP'], process.env['SNAP_REVISION']]));
 				} else {
