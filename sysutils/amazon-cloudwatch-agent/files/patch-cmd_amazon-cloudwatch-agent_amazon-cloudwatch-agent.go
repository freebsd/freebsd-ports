--- cmd/amazon-cloudwatch-agent/amazon-cloudwatch-agent.go.orig	2026-12-03 22:58:34 UTC
+++ cmd/amazon-cloudwatch-agent/amazon-cloudwatch-agent.go
@@ -378,7 +378,7 @@ func runAgent(ctx context.Context,
 		e = append(e, "--config="+uri)
 	}
 	cmd.SetArgs(e)
-	return cmd.Execute()
+	return cmd.ExecuteContext(ctx)
 }
 
 func getCollectorParams(factories otelcol.Factories, providerSettings otelcol.ConfigProviderSettings, loggingOptions []zap.Option) otelcol.CollectorSettings {
