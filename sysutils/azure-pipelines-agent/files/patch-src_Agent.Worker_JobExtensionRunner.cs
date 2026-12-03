--- src/Agent.Worker/JobExtensionRunner.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/JobExtensionRunner.cs
@@ -36,6 +36,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         public async Task RunAsync()
         {
             await _runAsync(ExecutionContext, _data);
+            return;
         }
     }
 }
