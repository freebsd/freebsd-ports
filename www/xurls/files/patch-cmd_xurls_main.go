--- cmd/xurls/main.go.orig	1979-11-29 23:00:00 UTC
+++ cmd/xurls/main.go
@@ -30,6 +30,8 @@ var (
 	versionFlag = flag.Bool("version", false, "")
 )
 
+var version string
+
 type boolString string
 
 func (s *boolString) Set(val string) error {
@@ -348,6 +350,9 @@ func readVersion() string {
 }
 
 func readVersion() string {
+	if version != "" {
+		return version
+	}
 	info, ok := debug.ReadBuildInfo()
 	if !ok {
 		return "(unknown)"
