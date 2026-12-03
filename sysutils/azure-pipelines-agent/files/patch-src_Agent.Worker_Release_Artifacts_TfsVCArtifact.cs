--- src/Agent.Worker/Release/Artifacts/TfsVCArtifact.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/Release/Artifacts/TfsVCArtifact.cs
@@ -57,6 +57,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             tfsVCEndpoint.Data.Add(Constants.EndpointData.SourceVersion, artifactDefinition.Version);
 
             await sourceProvider.GetSourceAsync(executionContext, tfsVCEndpoint, executionContext.CancellationToken);
+            return;
         }
 
         public IArtifactDetails GetArtifactDetails(IExecutionContext context, AgentArtifactDefinition agentArtifactDefinition)
