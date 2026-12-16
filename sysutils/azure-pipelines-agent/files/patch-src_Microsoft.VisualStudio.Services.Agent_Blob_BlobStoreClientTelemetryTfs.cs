--- src/Microsoft.VisualStudio.Services.Agent/Blob/BlobStoreClientTelemetryTfs.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Microsoft.VisualStudio.Services.Agent/Blob/BlobStoreClientTelemetryTfs.cs
@@ -37,6 +37,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Blob
         public async Task CommitTelemetryUpload(Guid planId, Guid jobId)
         {
             await (this.sender?.CommitTelemetryUpload(planId, jobId) ?? Task.CompletedTask);
+            return;
         }
 
         public Dictionary<string, object> GetArtifactDownloadTelemetry(Guid planId, Guid jobId)
