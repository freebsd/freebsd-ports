--- src/Agent.Worker/CodeCoverage/CodeCoveragePublisher.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/CodeCoverage/CodeCoveragePublisher.cs
@@ -47,6 +47,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         public async Task PublishCodeCoverageSummaryAsync(IAsyncCommandContext context, IEnumerable<CodeCoverageStatistics> coverageData, string project, CancellationToken cancellationToken)
         {
             await _codeCoverageServer.PublishCoverageSummaryAsync(context, _connection, project, _buildId, coverageData, cancellationToken);
+            return;
         }
 
         public async Task PublishCodeCoverageFilesAsync(IAsyncCommandContext context, Guid projectId, string jobId, long containerId, List<Tuple<string, string>> files, bool browsable, CancellationToken cancellationToken)
@@ -72,6 +73,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             });
 
             await Task.WhenAll(publishCCTasks);
+            return;
         }
     }
 }
