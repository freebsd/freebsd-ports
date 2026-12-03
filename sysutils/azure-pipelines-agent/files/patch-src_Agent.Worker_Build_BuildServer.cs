--- src/Agent.Worker/Build/BuildServer.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/Build/BuildServer.cs
@@ -71,7 +71,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             _buildHttpClient = _connection.GetClient<Build2.BuildHttpClient>();
         }
 
-        public async Task<Build2.BuildArtifact> AssociateArtifactAsync(
+        public Task<Build2.BuildArtifact> AssociateArtifactAsync(
             int buildId,
             Guid projectId,
             string name,
@@ -93,10 +93,10 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 }
             };
 
-            return await _buildHttpClient.CreateArtifactAsync(artifact, projectId, buildId, cancellationToken: cancellationToken);
+            return _buildHttpClient.CreateArtifactAsync(artifact, projectId, buildId, cancellationToken: cancellationToken);
         }
 
-        public async Task<Build2.Build> UpdateBuildNumber(
+        public Task<Build2.Build> UpdateBuildNumber(
             int buildId,
             Guid projectId,
             string buildNumber,
@@ -112,7 +112,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 },
             };
 
-            return await _buildHttpClient.UpdateBuildAsync(build, cancellationToken: cancellationToken);
+            return _buildHttpClient.UpdateBuildAsync(build, cancellationToken: cancellationToken);
         }
 
         public async Task<IEnumerable<string>> AddBuildTag(
