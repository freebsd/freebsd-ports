--- internal/audiocore/ffmpeg/stream_unix.go.orig	2026-11-22 13:30:00 UTC
+++ internal/audiocore/ffmpeg/stream_unix.go
@@ -1,4 +1,4 @@
-//go:build linux || darwin
+//go:build linux || darwin || freebsd
 
 package ffmpeg
 
