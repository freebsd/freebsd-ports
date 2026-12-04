--- tool/processors/question/metrics/metrics.go.orig	2026-12-03 23:36:15 UTC
+++ tool/processors/question/metrics/metrics.go
@@ -23,7 +23,7 @@ func (p *processor) NextProcessor(ctx *runtime.Context
 }
 
 func (p *processor) NextProcessor(ctx *runtime.Context, config *data.Config) interface{} {
-	if ctx.OsParameter == util.OsTypeWindows {
+	if ctx.OsParameter == util.OsTypeWindows || ctx.OsParameter == util.OsTypeFreeBSD {
 		return logs.Processor
 	} else {
 		return linuxMigration.Processor
