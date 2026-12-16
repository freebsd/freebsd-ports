Skip tests for bundled dependencies.

--- internal/command/root/source_rules_test.go.orig	2026-12-07 22:18:39 UTC
+++ internal/command/root/source_rules_test.go
@@ -388,7 +388,7 @@ func TestSource_OnlyTheCLIExits(t *testing.T) {
 func TestSource_OnlyTheCLIExits(t *testing.T) {
 	checkSourceRule(t, osExitAllowlist, sourceRule{
 		// cmd/ and scripts/ hold separate programs, which exit as they like.
-		inScope: func(p string) bool { return p != "main.go" && !underAny(p, "internal/cli", "cmd", "scripts") },
+		inScope: func(p string) bool { return p != "main.go" && !underAny(p, "internal/cli", "cmd", "scripts", "vendor") },
 		find: func(sf sourceFile) []token.Position {
 			return pkgRefs(sf, "os", func(member string) bool { return member == "Exit" })
 		},
