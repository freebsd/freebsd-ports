--- src/Agent.Plugins/TestResultParser/Plugin/TestResultLogPlugin.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/TestResultParser/Plugin/TestResultLogPlugin.cs
@@ -85,6 +85,7 @@ namespace Agent.Plugins.Log.TestResultParser.Plugin
         public async Task ProcessLineAsync(IAgentLogPluginContext context, Pipelines.TaskStepDefinitionReference step, string line)
         {
             await _inputDataParser.ProcessDataAsync(line);
+            return;
         }
 
         /// <inheritdoc />
@@ -230,6 +231,7 @@ namespace Agent.Plugins.Log.TestResultParser.Plugin
 
             // Publish the initial telemetry event in case we are not able to fire the cumulative one for whatever reason
             await _telemetry.PublishTelemetryAsync("TestResultParserInitialize", props);
+            return;
         }
 
         private readonly ILogParserGateway _inputDataParser = new LogParserGateway();
