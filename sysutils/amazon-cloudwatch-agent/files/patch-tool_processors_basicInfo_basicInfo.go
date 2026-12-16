--- tool/processors/basicInfo/basicInfo.go.orig	2026-12-03 23:36:15 UTC
+++ tool/processors/basicInfo/basicInfo.go
@@ -45,7 +45,7 @@ func whichOS(ctx *runtime.Context) {
 
 func whichOS(ctx *runtime.Context) {
 	defaultOption := 1
-	opts := []string{util.OsTypeLinux, util.OsTypeWindows, util.OsTypeDarwin}
+	opts := []string{util.OsTypeLinux, util.OsTypeWindows, util.OsTypeDarwin, util.OsTypeFreeBSD}
 	for i, opt := range opts {
 		if util.CurOS() == opt {
 			defaultOption = i + 1
