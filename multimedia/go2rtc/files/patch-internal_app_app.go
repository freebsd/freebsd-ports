--- internal/app/app.go.orig	2026-12-17 00:00:00 UTC
+++ internal/app/app.go
@@ -126,7 +126,7 @@ func readRevisionTime() (revision, vcsTime string) {
 		// Check version from -buildvcs info
 		// Format for tagged version : v1.9.13
 		// Format for modified code:   v1.9.14-0.20251215184105-753d6617ab58+dirty
-		if info.Main.Version != "v"+Version {
+		if info.Main.Version != "(devel)" && info.Main.Version != "v"+Version {
 			// Format: 1.9.13+dev.753d661[.dirty]
 			// Compatible with "awesomeversion" and "packaging.version" from python.
 			// Version will be larger than the previous release, but smaller than the next release.
