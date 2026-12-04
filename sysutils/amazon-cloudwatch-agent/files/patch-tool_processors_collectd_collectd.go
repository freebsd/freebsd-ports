--- tool/processors/collectd/collectd.go.orig	2026-12-04 17:39:33 UTC
+++ tool/processors/collectd/collectd.go
@@ -21,7 +21,12 @@ func (p *processor) Process(ctx *runtime.Context, conf
 	if ctx.OsParameter == util.OsTypeWindows {
 		return
 	}
-	yes := util.Yes("Do you want to monitor metrics from CollectD? WARNING: CollectD must be installed or the Agent will fail to start")
+	// collectd is not in the FreeBSD base system: default to no.
+	ask := util.Yes
+	if ctx.OsParameter == util.OsTypeFreeBSD {
+		ask = util.No
+	}
+	yes := ask("Do you want to monitor metrics from CollectD? WARNING: CollectD must be installed or the Agent will fail to start")
 	if yes {
 		collection := config.MetricsConf().Collection()
 		collection.CollectD = new(collectd.CollectD)
