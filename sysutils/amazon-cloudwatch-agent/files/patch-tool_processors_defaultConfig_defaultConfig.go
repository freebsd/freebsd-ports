--- tool/processors/defaultConfig/defaultConfig.go.orig	2026-12-03 23:36:15 UTC
+++ tool/processors/defaultConfig/defaultConfig.go
@@ -35,7 +35,7 @@ func (p *processor) NextProcessor(ctx *runtime.Context
 		wantEC2AggregateDimensions(ctx)
 		metricsCollectInterval(ctx)
 	} else {
-		if ctx.OsParameter == util.OsTypeWindows {
+		if ctx.OsParameter == util.OsTypeWindows || ctx.OsParameter == util.OsTypeFreeBSD {
 			return logs.Processor
 		} else {
 			return linux.Processor
@@ -66,7 +66,7 @@ func (p *processor) NextProcessor(ctx *runtime.Context
 			log.Panicf("Unknown default config: %s", whichDefaultConfig)
 		}
 		if config.SatisfiedWithCurrentConfig(ctx) {
-			if ctx.OsParameter == util.OsTypeWindows {
+			if ctx.OsParameter == util.OsTypeWindows || ctx.OsParameter == util.OsTypeFreeBSD {
 				return logs.Processor
 			} else {
 				return linux.Processor
