--- tool/util/util.go.orig	1979-11-29 23:00:00 UTC
+++ tool/util/util.go
@@ -33,6 +33,7 @@ const (
 	OsTypeLinux        = "linux"
 	OsTypeWindows      = "windows"
 	OsTypeDarwin       = "darwin"
+	OsTypeFreeBSD      = "freebsd"
 
 	MapKeyMetricsCollectionInterval = "metrics_collection_interval"
 	MapKeyInstances                 = "resources"
@@ -71,6 +72,9 @@ func ConfigFilePath() string {
 }
 
 func ConfigFilePath() string {
+	if sysruntime.GOOS == "freebsd" {
+		return "/opt/aws/amazon-cloudwatch-agent/etc/amazon-cloudwatch-agent.json"
+	}
 	return filepath.Join(CurPath(), configJsonFileName)
 }
 
