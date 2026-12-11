-- Add FreeBSD to the build constraint for worker/baggageclaim/volume/filesystem_unix.go,
-- because the pathKnown helper is required on all Unix-like platforms, not only Linux/macOS.
-- Without this the FreeBSD build fails with: undefined: pathKnown
-- No upstream issue reference available.
--- worker/baggageclaim/volume/filesystem_unix.go.orig	2026-12-11 17:37:43 UTC
+++ worker/baggageclaim/volume/filesystem_unix.go
@@ -1,4 +1,4 @@
-//go:build linux || darwin
+//go:build linux || darwin || freebsd
 
 package volume
 
