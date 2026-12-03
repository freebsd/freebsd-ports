--- src/Microsoft.VisualStudio.Services.Agent/Blob/CustomerIntelligenceTelemetrySender.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Microsoft.VisualStudio.Services.Agent/Blob/CustomerIntelligenceTelemetrySender.cs
@@ -105,6 +105,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Blob
                 Properties = ciData
             };
             await _ciClient.PublishEventsAsync(new[] { ciEvent });
+            return;
         }
 
         public Dictionary<string, object> GetArtifactDownloadTelemetry(Guid planId, Guid jobId)
