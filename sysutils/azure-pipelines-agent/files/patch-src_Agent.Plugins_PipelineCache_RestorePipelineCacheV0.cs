--- src/Agent.Plugins/PipelineCache/RestorePipelineCacheV0.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/PipelineCache/RestorePipelineCacheV0.cs
@@ -32,6 +32,7 @@ namespace Agent.Plugins.PipelineCache
                 path,
                 context.GetInput(PipelineCacheTaskPluginConstants.CacheHitVariable, required: false),
                 token);
+            return;
         }
     }
 }
\ No newline at end of file
