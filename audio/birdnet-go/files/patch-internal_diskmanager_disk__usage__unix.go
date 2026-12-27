--- internal/diskmanager/disk_usage_unix.go.orig	2026-11-22 13:30:00 UTC
+++ internal/diskmanager/disk_usage_unix.go
@@ -1,4 +1,4 @@
-//go:build linux || darwin
+//go:build linux || darwin || freebsd
 
 package diskmanager
 
@@ -47,7 +47,10 @@ func GetAvailableSpace(baseDir string) (uint64, error)
 		return 0, fmt.Errorf("diskmanager: invalid block size %d from filesystem", stat.Bsize)
 	}
 	bsize := uint64(stat.Bsize) // Bsize validated as positive, safe conversion
-	return stat.Bavail * bsize, nil
+	if stat.Bavail <= 0 {
+		return 0, nil
+	}
+	return uint64(stat.Bavail) * bsize, nil
 }
 
 // GetDetailedDiskUsage returns the total and used disk space in bytes for the filesystem containing the given path.
@@ -86,7 +89,10 @@ func GetDetailedDiskUsage(path string) (DiskSpaceInfo,
 
 	bsize := uint64(stat.Bsize) // Bsize validated as positive, safe conversion
 	totalBytes := stat.Blocks * bsize
-	freeBytes := stat.Bavail * bsize // Available to non-root user
+	var freeBytes uint64
+	if stat.Bavail > 0 {
+		freeBytes = uint64(stat.Bavail) * bsize // Available to non-root user
+	}
 	usedBytes := totalBytes - freeBytes
 
 	return DiskSpaceInfo{
