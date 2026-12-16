--- src/Agent.Plugins/TestFilePublisher/Plugin/TestFilePublisherLogPlugin.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/TestFilePublisher/Plugin/TestFilePublisherLogPlugin.cs
@@ -87,6 +87,7 @@ namespace Agent.Plugins.Log.TestFilePublisher
         public async Task ProcessLineAsync(IAgentLogPluginContext context, Pipelines.TaskStepDefinitionReference step, string line)
         {
             await Task.CompletedTask;
+            return;
         }
 
         /// <inheritdoc />
@@ -267,6 +268,7 @@ namespace Agent.Plugins.Log.TestFilePublisher
 
             // Publish the initial telemetry event in case we are not able to fire the cumulative one for whatever reason
             await _telemetry.PublishTelemetryAsync("TestFilePublisherInitialize", props);
+            return;
         }
 
         private void PopulateSearchFolders(IAgentLogPluginContext context, string searchFolders)
