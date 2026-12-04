--- policy/files/permschecker.go.orig	2026-12-04 22:38:26 UTC
+++ policy/files/permschecker.go
@@ -40,7 +40,7 @@ func (u *PermsChecker) CheckPerm(path string, requireP
 
 	// if the requiredOwner or requiredGroup are specified then run stat and check if they match
 	if requiredOwner != "" || requiredGroup != "" {
-		statOutput, err := u.CmdRunner("stat", "-c", "%U %G", path)
+		statOutput, err := u.CmdRunner("stat", "-f", "%Su %Sg", path)
 		if err != nil {
 			return fmt.Errorf("failed to run stat: %w", err)
 		}
