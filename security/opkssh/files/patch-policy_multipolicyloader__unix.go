--- policy/multipolicyloader_unix.go.orig	2026-12-04 05:03:39 UTC
+++ policy/multipolicyloader_unix.go
@@ -43,7 +43,8 @@ func ReadWithSudoScript(h *HomePolicyLoader, username 
 	if err != nil {
 		return nil, fmt.Errorf("error getting opkssh executable path: %w", err)
 	}
-	cmd := exec.Command("sudo", "-n", opkBin, "readhome", username)
+	// sshd runs the AuthorizedKeysCommand with PATH=/usr/bin:/bin:/usr/sbin:/sbin.
+	cmd := exec.Command("%%LOCALBASE%%/bin/sudo", "-n", opkBin, "readhome", username)
 
 	homePolicyFileBytes, err := cmd.CombinedOutput()
 	if err != nil {
