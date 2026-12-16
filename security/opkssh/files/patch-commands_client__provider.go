--- commands/client_provider.go.orig	2026-12-04 04:44:14 UTC
+++ commands/client_provider.go
@@ -116,7 +116,7 @@ func (c *ClientProviderAddCmd) Run() error {
 		action = "Replaced"
 	}
 	fmt.Fprintf(c.Out, "%s provider %s (%s) in %s\n", action, c.Alias, c.Issuer, c.ConfigPath)
-	fmt.Fprintf(c.Out, "Servers must trust this client ID. On each server, add this line to /etc/opk/providers:\n")
+	fmt.Fprintf(c.Out, "Servers must trust this client ID. On each server, add this line to %%PREFIX%%/etc/opk/providers:\n")
 	fmt.Fprintf(c.Out, "  %s %s 24h\n", c.Issuer, c.ClientID)
 	return nil
 }
