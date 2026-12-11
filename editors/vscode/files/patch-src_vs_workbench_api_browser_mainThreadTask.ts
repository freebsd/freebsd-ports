--- src/vs/workbench/api/browser/mainThreadTask.ts.orig	2026-12-09 05:19:55 UTC
+++ src/vs/workbench/api/browser/mainThreadTask.ts
@@ -819,6 +819,7 @@ export class MainThreadTask extends Disposable impleme
 				platform = Platform.Platform.Mac;
 				break;
 			case 'linux':
+			case 'freebsd':
 				platform = Platform.Platform.Linux;
 				break;
 			default:
