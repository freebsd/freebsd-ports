--- mlxrunner/cache_disk_unix.go.orig	2026-12-11 14:09:16 UTC
+++ mlxrunner/cache_disk_unix.go
@@ -26,8 +26,8 @@ func cacheDiskSpace(path string) (int64, int64, error)
 	if err := unix.Statfs(path, &stat); err != nil {
 		return 0, 0, err
 	}
-	blockSize := uint64(stat.Bsize)
-	return int64(stat.Blocks * blockSize), int64(stat.Bavail * blockSize), nil
+	blockSize := int64(stat.Bsize)
+	return int64(int64(stat.Blocks) * blockSize), int64(stat.Bavail * blockSize), nil
 }
 
 func openCheckpointLock(path string) (*os.File, error) {
