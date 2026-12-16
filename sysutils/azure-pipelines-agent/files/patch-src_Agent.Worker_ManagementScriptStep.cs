--- src/Agent.Worker/ManagementScriptStep.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/ManagementScriptStep.cs
@@ -78,6 +78,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
 
             // Run the task.
             await handler.RunAsync();
+            return;
         }
     }
 }
\ No newline at end of file
