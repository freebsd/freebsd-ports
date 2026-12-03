--- src/Agent.Worker/TestResults/Legacy/TestRunPublisher.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/TestResults/Legacy/TestRunPublisher.cs
@@ -506,6 +506,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                  await CreateTestRunAttachmentAsync(testRunId, file, cancellationToken);
              });
             await Task.WhenAll(attachFilesTasks);
+            return;
         }
 
         private async Task CreateTestRunAttachmentAsync(int testRunId, string zipFile, CancellationToken cancellationToken)
