--- src/Agent.Worker/TestResults/TestDataPublisher.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/TestResults/TestDataPublisher.cs
@@ -141,7 +141,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 {
                     var testRunData = testDataProvider.GetTestRunData();
 
-                    if (!testCaseResults.IsNullOrEmpty())
+                    if ((testCaseResults?.Length ?? 0) != 0)
                     {
                         //Dictionary because FQN to Test Case Results is 1 to many
                         Dictionary<string, List<TestCaseResult>> testResultByFQN = new();
