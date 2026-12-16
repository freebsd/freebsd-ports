--- default-rsync.lua.orig	2026-12-02 20:25:52 UTC
+++ default-rsync.lua
@@ -805,7 +805,7 @@ rsync.exitcodes  = default.rsyncExitCode
 rsync.rsync =
 {
 	-- The rsync binary to be called.
-	binary        = 'rsync',
+	binary        = '%%LOCALBASE%%/bin/rsync',
 	links         = true,
 	times         = true,
 	protect_args  = true
