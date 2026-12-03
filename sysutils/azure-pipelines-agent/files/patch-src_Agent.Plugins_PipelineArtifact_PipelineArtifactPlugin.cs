--- src/Agent.Plugins/PipelineArtifact/PipelineArtifactPlugin.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/PipelineArtifact/PipelineArtifactPlugin.cs
@@ -33,6 +33,7 @@ namespace Agent.Plugins.PipelineArtifact
             this.tracer = context.CreateArtifactsTracer();
 
             await ProcessCommandInternalAsync(context, targetPath, token);
+            return;
         }
 
         // Process the command with preprocessed arguments.
