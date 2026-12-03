--- internal/staticsources/handler.go.orig	2026-12-02 17:12:35 UTC
+++ internal/staticsources/handler.go
@@ -16,7 +16,7 @@ import (
 	sshls "github.com/bluenviron/mediamtx/internal/staticsources/hls"
 	ssmoq "github.com/bluenviron/mediamtx/internal/staticsources/moq"
 	ssmpegts "github.com/bluenviron/mediamtx/internal/staticsources/mpegts"
-	ssrpicamera "github.com/bluenviron/mediamtx/internal/staticsources/rpicamera"
+//	ssrpicamera "github.com/bluenviron/mediamtx/internal/staticsources/rpicamera"
 	ssrtmp "github.com/bluenviron/mediamtx/internal/staticsources/rtmp"
 	ssrtp "github.com/bluenviron/mediamtx/internal/staticsources/rtp"
 	ssrtsp "github.com/bluenviron/mediamtx/internal/staticsources/rtsp"
@@ -189,13 +189,13 @@ func (s *Handler) Initialize() {
 			Parent:            s,
 		}
 
-	case s.Conf.Source == "rpiCamera":
-		s.instance = &ssrpicamera.Source{
-			UDPMaxPayloadSize: s.UDPMaxPayloadSize,
-			RTSPEncryption:    s.RTSPEncryption,
-			LogLevel:          s.LogLevel,
-			Parent:            s,
-		}
+//	case s.Conf.Source == "rpiCamera":
+//		s.instance = &ssrpicamera.Source{
+//			UDPMaxPayloadSize: s.UDPMaxPayloadSize,
+//			RTSPEncryption:    s.RTSPEncryption,
+//			LogLevel:          s.LogLevel,
+//			Parent:            s,
+//		}
 
 	default:
 		panic("should not happen")
