--- src/Agent.Plugins/PipelineCache/PipelineCacheTaskPluginBase.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/PipelineCache/PipelineCacheTaskPluginBase.cs
@@ -127,6 +127,7 @@ namespace Agent.Plugins.PipelineCache
                 restoreKeysGenerator,
                 path,
                 token);
+            return;
         }
 
         // Process the command with preprocessed arguments.
