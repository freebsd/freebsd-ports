--- src/Agent.Plugins/Artifact/BuildServer.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/Artifact/BuildServer.cs
@@ -24,7 +24,7 @@ namespace Agent.Plugins
         }
 
         // Associate the specified artifact with a build, along with custom data.
-        public async Task<BuildArtifact> AssociateArtifactAsync(
+        public Task<BuildArtifact> AssociateArtifactAsync(
             Guid projectId,
             int pipelineId,
             string name,
@@ -46,51 +46,51 @@ namespace Agent.Plugins
                 }
             };
 
-            return await _buildHttpClient.CreateArtifactAsync(artifact, projectId, pipelineId, cancellationToken: cancellationToken);
+            return _buildHttpClient.CreateArtifactAsync(artifact, projectId, pipelineId, cancellationToken: cancellationToken);
         }
 
         // Get named artifact from a build
-        public async Task<BuildArtifact> GetArtifact(
+        public Task<BuildArtifact> GetArtifact(
             Guid projectId,
             int pipelineId,
             string name,
             CancellationToken cancellationToken)
         {
-            return await _buildHttpClient.GetArtifactAsync(projectId, pipelineId, name, cancellationToken: cancellationToken);
+            return _buildHttpClient.GetArtifactAsync(projectId, pipelineId, name, cancellationToken: cancellationToken);
         }
 
-        public async Task<List<BuildArtifact>> GetArtifactsAsync(
+        public Task<List<BuildArtifact>> GetArtifactsAsync(
             Guid project,
             int pipelineId,
             CancellationToken cancellationToken)
         {
-            return await _buildHttpClient.GetArtifactsAsync(project, pipelineId, userState: null, cancellationToken: cancellationToken);
+            return _buildHttpClient.GetArtifactsAsync(project, pipelineId, userState: null, cancellationToken: cancellationToken);
         }
 
         //Get artifact with project name.
-        public async Task<BuildArtifact> GetArtifactWithProjectNameAsync(
+        public Task<BuildArtifact> GetArtifactWithProjectNameAsync(
             string project,
             int pipelineId,
             string name,
             CancellationToken cancellationToken)
         {
-            return await _buildHttpClient.GetArtifactAsync(project, pipelineId, name, cancellationToken: cancellationToken);
+            return _buildHttpClient.GetArtifactAsync(project, pipelineId, name, cancellationToken: cancellationToken);
         }
 
-        public async Task<List<BuildArtifact>> GetArtifactsWithProjectNameAsync(
+        public Task<List<BuildArtifact>> GetArtifactsWithProjectNameAsync(
             string project,
             int pipelineId,
             CancellationToken cancellationToken)
         {
-            return await _buildHttpClient.GetArtifactsAsync(project, pipelineId, userState: null, cancellationToken: cancellationToken);
+            return _buildHttpClient.GetArtifactsAsync(project, pipelineId, userState: null, cancellationToken: cancellationToken);
         }
 
-        public async Task<List<BuildDefinitionReference>> GetDefinitionsAsync(
+        public Task<List<BuildDefinitionReference>> GetDefinitionsAsync(
             Guid project,
             string definitionName,
             CancellationToken cancellationToken)
         {
-            return await _buildHttpClient.GetDefinitionsAsync(project, definitionName, cancellationToken: cancellationToken);
+            return _buildHttpClient.GetDefinitionsAsync(project, definitionName, cancellationToken: cancellationToken);
         }
     }
 }
