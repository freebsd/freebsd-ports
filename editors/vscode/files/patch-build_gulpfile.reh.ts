--- build/gulpfile.reh.ts.orig	2026-12-01 22:46:00 UTC
+++ build/gulpfile.reh.ts
@@ -338,6 +338,7 @@ function packageTask(type: string, platform: string, a
 						json.agentSdks = agentSdks;
 					}
 				}
+				json.serverDownloadUrlTemplate = 'https://github.com/tagattie/FreeBSD-VSCode/releases/download/%%DISTVERSION%%/vscode-reh-${os}-${arch}-%%DISTVERSION%%.tar.gz';
 				return json;
 			}))
 			.pipe(through(function (file: File.BufferFile) {
