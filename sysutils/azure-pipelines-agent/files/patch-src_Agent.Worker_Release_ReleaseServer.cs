--- src/Agent.Worker/Release/ReleaseServer.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/Release/ReleaseServer.cs
@@ -73,7 +73,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             return artifacts;
         }
 
-        public async Task<RMContracts.Release> UpdateReleaseName(
+        public Task<RMContracts.Release> UpdateReleaseName(
             string releaseId,
             Guid projectId,
             string releaseName,
@@ -85,7 +85,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 Comment = StringUtil.Loc("RMUpdateReleaseNameForReleaseComment", releaseName)
             };
 
-            return await _releaseHttpClient.UpdateReleaseResourceAsync(updateMetadata, projectId, int.Parse(releaseId), cancellationToken: cancellationToken);
+            return _releaseHttpClient.UpdateReleaseResourceAsync(updateMetadata, projectId, int.Parse(releaseId), cancellationToken: cancellationToken);
         }
     }
 }
\ No newline at end of file
