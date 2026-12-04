--- translator/config/os.go.orig	1979-11-29 23:00:00 UTC
+++ translator/config/os.go
@@ -24,6 +24,9 @@ func ToValidOs(os string) string {
 	}
 
 	formattedOs := strings.ToLower(os)
+	if formattedOs == "freebsd" {
+		formattedOs = OS_TYPE_LINUX
+	}
 	for _, val := range supportedOs {
 		if formattedOs == val {
 			return formattedOs
