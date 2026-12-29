--- internal/vault/types_settings.go.orig	1979-11-29 15:00:00 UTC
+++ internal/vault/types_settings.go
@@ -92,7 +92,7 @@ func newDefaultSettings(gluonDir string) Settings {
 		ProxyAllowed:      false,
 		ShowAllMail:       true,
 		Autostart:         true,
-		AutoUpdate:        true,
+		AutoUpdate:        false,
 		TelemetryDisabled: false,
 
 		LastVersion: "0.0.0",
