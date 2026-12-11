--- src/vs/code/electron-main/app.ts.orig	2026-12-09 05:19:55 UTC
+++ src/vs/code/electron-main/app.ts
@@ -1241,6 +1241,7 @@ export class CodeApplication extends Disposable {
 				break;
 
 			case 'linux':
+			case 'freebsd':
 				if (isLinuxSnap) {
 					services.set(IUpdateService, new SyncDescriptor(SnapUpdateService, [process.env['SNAP'], process.env['SNAP_REVISION']]));
 				} else {
