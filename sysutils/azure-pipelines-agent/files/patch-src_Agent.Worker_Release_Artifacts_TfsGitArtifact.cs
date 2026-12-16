--- src/Agent.Worker/Release/Artifacts/TfsGitArtifact.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/Release/Artifacts/TfsGitArtifact.cs
@@ -52,6 +52,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             tfsGitEndpoint.Data.Add("GitLfsSupport", gitArtifactDetails.GitLfsSupport);
 
             await sourceProvider.GetSourceAsync(executionContext, tfsGitEndpoint, executionContext.CancellationToken);
+            return;
         }
 
         public IArtifactDetails GetArtifactDetails(IExecutionContext context, AgentArtifactDefinition agentArtifactDefinition)
