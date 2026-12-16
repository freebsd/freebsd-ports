--- src/Agent.Worker/Release/Artifacts/GitHubArtifact.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/Release/Artifacts/GitHubArtifact.cs
@@ -64,6 +64,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             gitHubEndpoint.Data.Add("GitLfsSupport", gitHubDetails.GitLfsSupport);
 
             await sourceProvider.GetSourceAsync(executionContext, gitHubEndpoint, executionContext.CancellationToken);
+            return;
         }
 
         public IArtifactDetails GetArtifactDetails(
