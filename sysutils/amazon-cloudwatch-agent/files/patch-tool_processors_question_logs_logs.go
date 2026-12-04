--- tool/processors/question/logs/logs.go.orig	2026-12-03 23:36:15 UTC
+++ tool/processors/question/logs/logs.go
@@ -12,6 +12,7 @@ import (
 	"github.com/aws/amazon-cloudwatch-agent/tool/processors"
 	"github.com/aws/amazon-cloudwatch-agent/tool/processors/question/events"
 	"github.com/aws/amazon-cloudwatch-agent/tool/processors/question/journald"
+	"github.com/aws/amazon-cloudwatch-agent/tool/processors/tracesconfig"
 	"github.com/aws/amazon-cloudwatch-agent/tool/runtime"
 	"github.com/aws/amazon-cloudwatch-agent/tool/util"
 	"github.com/aws/amazon-cloudwatch-agent/translator"
@@ -28,6 +29,9 @@ func (p *processor) NextProcessor(ctx *runtime.Context
 func (p *processor) NextProcessor(ctx *runtime.Context, config *data.Config) interface{} {
 	if ctx.OsParameter == util.OsTypeWindows {
 		return events.Processor
+	}
+	if ctx.OsParameter == util.OsTypeFreeBSD {
+		return tracesconfig.Processor
 	}
 	return journald.Processor
 }
