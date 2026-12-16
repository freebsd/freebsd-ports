--- src/Agent.Worker/TestResults/ResultsCommandExtension.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/TestResults/ResultsCommandExtension.cs
@@ -385,7 +385,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                     publisher.InitializePublisher(executionContext, teamProject, connection, input.TestRunner);
 
                     var publishOptions = GetPublishOptions(input);
-                    if (!input.TestCaseResults.IsNullOrEmpty() && !input.TestPlanId.IsNullOrEmpty())
+                    if ((input.TestCaseResults?.Length ?? 0) != 0 && !string.IsNullOrEmpty(input.TestPlanId))
                     {
                         isTestRunOutcomeFailed = await publisher.PublishAsync(testRunContext, input.TestResultFiles, input.TestCaseResults, publishOptions, executionContext.CancellationToken);
                     }
