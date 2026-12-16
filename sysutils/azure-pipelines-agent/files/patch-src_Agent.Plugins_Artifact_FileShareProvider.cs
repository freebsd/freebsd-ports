--- src/Agent.Plugins/Artifact/FileShareProvider.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/Artifact/FileShareProvider.cs
@@ -53,6 +53,7 @@ namespace Agent.Plugins
             AgentTaskPluginExecutionContext context)
         {
             await DownloadMultipleArtifactsAsync(downloadParameters, new List<BuildArtifact> { buildArtifact }, cancellationToken, context);
+            return;
         }
 
         public async Task DownloadMultipleArtifactsAsync(
