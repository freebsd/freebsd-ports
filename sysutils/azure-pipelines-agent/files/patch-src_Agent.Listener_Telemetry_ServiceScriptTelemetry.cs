--- src/Agent.Listener/Telemetry/ServiceScriptTelemetry.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Listener/Telemetry/ServiceScriptTelemetry.cs
@@ -27,6 +27,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Listen
                 { "ServiceScriptStatus", status }
             };
             await ListenerFailureTelemetry.PublishAsync(context, "ServiceScriptUpdateCheck", properties, trace);
+            return;
         }
     }
 }
