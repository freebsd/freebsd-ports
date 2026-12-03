--- src/Agent.Plugins/PipelineCache/SavePipelineCacheV0.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/PipelineCache/SavePipelineCacheV0.cs
@@ -61,6 +61,7 @@ namespace Agent.Plugins.PipelineCache
             }
 
             await base.RunAsync(context, token);
+            return;
         }
 
         protected override async Task ProcessCommandInternalAsync(
@@ -97,6 +98,7 @@ namespace Agent.Plugins.PipelineCache
                 path,
                 token,
                 contentFormat);
+            return;
         }
     }
 }
