--- src/Agent.Worker/TestResults/Legacy/TestResultsServer.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/TestResults/Legacy/TestResultsServer.cs
@@ -52,58 +52,58 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             }
         }
 
-        public async Task<CodeCoverageSummary> UpdateCodeCoverageSummaryAsync(VssConnection connection, string project, int buildId)
+        public Task<CodeCoverageSummary> UpdateCodeCoverageSummaryAsync(VssConnection connection, string project, int buildId)
         {
             TestResultsHttpClient tcmClient = connection.GetClient<TestResultsHttpClient>();
-            return await tcmClient.UpdateCodeCoverageSummaryAsync(project, buildId);
+            return tcmClient.UpdateCodeCoverageSummaryAsync(project, buildId);
         }
 
-        public async Task<List<TestCaseResult>> AddTestResultsToTestRunAsync(
+        public Task<List<TestCaseResult>> AddTestResultsToTestRunAsync(
             TestCaseResult[] currentBatch,
             string projectName,
             int testRunId,
             CancellationToken cancellationToken = default(CancellationToken))
         {
-            return await TestHttpClient.AddTestResultsToTestRunAsync(currentBatch, projectName, testRunId, cancellationToken);
+            return TestHttpClient.AddTestResultsToTestRunAsync(currentBatch, projectName, testRunId, cancellationToken);
         }
 
-        public async Task<TestRun> CreateTestRunAsync(
+        public Task<TestRun> CreateTestRunAsync(
            string projectName,
            RunCreateModel testRunData,
            CancellationToken cancellationToken = default(CancellationToken))
         {
-            return await TestHttpClient.CreateTestRunAsync(testRunData, projectName, cancellationToken);
+            return TestHttpClient.CreateTestRunAsync(testRunData, projectName, cancellationToken);
         }
 
-        public async Task<TestRun> UpdateTestRunAsync(
+        public Task<TestRun> UpdateTestRunAsync(
          string projectName,
          int testRunId,
          RunUpdateModel updateModel,
          CancellationToken cancellationToken = default(CancellationToken))
         {
-            return await TestHttpClient.UpdateTestRunAsync(updateModel, projectName, testRunId, cancellationToken);
+            return TestHttpClient.UpdateTestRunAsync(updateModel, projectName, testRunId, cancellationToken);
         }
 
-        public async Task<TestAttachmentReference> CreateTestRunAttachmentAsync(
+        public Task<TestAttachmentReference> CreateTestRunAttachmentAsync(
             TestAttachmentRequestModel reqModel,
             string projectName,
             int testRunId,
          CancellationToken cancellationToken = default(CancellationToken))
         {
-            return await TestHttpClient.CreateTestRunAttachmentAsync(reqModel, projectName, testRunId, cancellationToken);
+            return TestHttpClient.CreateTestRunAttachmentAsync(reqModel, projectName, testRunId, cancellationToken);
         }
 
-        public async Task<TestAttachmentReference> CreateTestResultAttachmentAsync(
+        public Task<TestAttachmentReference> CreateTestResultAttachmentAsync(
             TestAttachmentRequestModel reqModel,
             string projectName,
             int testRunId,
             int testCaseResultId,
             CancellationToken cancellationToken = default(CancellationToken))
         {
-            return await TestHttpClient.CreateTestResultAttachmentAsync(reqModel, projectName, testRunId, testCaseResultId, cancellationToken);
+            return TestHttpClient.CreateTestResultAttachmentAsync(reqModel, projectName, testRunId, testCaseResultId, cancellationToken);
         }
 
-        public async Task<TestAttachmentReference> CreateTestSubResultAttachmentAsync(
+        public Task<TestAttachmentReference> CreateTestSubResultAttachmentAsync(
             TestAttachmentRequestModel reqModel,
             string projectName,
             int testRunId,
@@ -111,27 +111,27 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             int testSubResultId,
             CancellationToken cancellationToken = default(CancellationToken))
         {
-            return await TestHttpClient.CreateTestSubResultAttachmentAsync(reqModel, projectName, testRunId, testCaseResultId, testSubResultId, cancellationToken);
+            return TestHttpClient.CreateTestSubResultAttachmentAsync(reqModel, projectName, testRunId, testCaseResultId, testSubResultId, cancellationToken);
         }
 
-        public async Task<TestResultsSettings> GetTestResultsSettingsAsync(string project, TestResultsSettingsType? settingsType = null, object userState = null, CancellationToken cancellationToken = default(CancellationToken))
+        public Task<TestResultsSettings> GetTestResultsSettingsAsync(string project, TestResultsSettingsType? settingsType = null, object userState = null, CancellationToken cancellationToken = default(CancellationToken))
         {
-            return await TestHttpClient.GetTestResultsSettingsAsync(project, settingsType);
+            return TestHttpClient.GetTestResultsSettingsAsync(project, settingsType);
         }
 
-        public async Task<TestRunStatistic> GetTestRunStatisticsAsync(
+        public Task<TestRunStatistic> GetTestRunStatisticsAsync(
             string project,
             int runId,
             object userState = null,
             CancellationToken cancellationToken = default(CancellationToken))
         {
-            return await TestHttpClient.GetTestRunStatisticsAsync(project, runId, cancellationToken);
+            return TestHttpClient.GetTestRunStatisticsAsync(project, runId, cancellationToken);
         }
 
-        public async Task<TestRunStatistic> GetTestRunSummaryByOutcomeAsync(string project, int runId, object userState = null,
+        public Task<TestRunStatistic> GetTestRunSummaryByOutcomeAsync(string project, int runId, object userState = null,
             CancellationToken cancellationToken = default)
         {
-            return await TestHttpClient.GetTestRunSummaryByOutcomeAsync(project, runId, cancellationToken: cancellationToken);
+            return TestHttpClient.GetTestRunSummaryByOutcomeAsync(project, runId, cancellationToken: cancellationToken);
         }
 
         private static bool GetFeatureFlagState(IExecutionContext executionContext, VssConnection connection, string FFName)
