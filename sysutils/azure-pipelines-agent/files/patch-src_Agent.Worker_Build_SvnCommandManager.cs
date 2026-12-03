--- src/Agent.Worker/Build/SvnCommandManager.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/Build/SvnCommandManager.cs
@@ -517,6 +517,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 "--revision", mapping.Revision,
                 "--depth", ToDepthArgument(mapping.Depth),
                 mapping.IgnoreExternals ? "--ignore-externals" : null);
+            return;
         }
 
         /// <summary>
@@ -535,6 +536,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 "--revision", mapping.Revision,
                 "--depth", ToDepthArgument(mapping.Depth),
                 mapping.IgnoreExternals ? "--ignore-externals" : null);
+            return;
         }
 
         /// <summary>
@@ -552,6 +554,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 "--revision", mapping.Revision,
                 "--depth", ToDepthArgument(mapping.Depth),
                 mapping.IgnoreExternals ? "--ignore-externals" : null);
+            return;
         }
 
         private string BuildSvnUri(string serverPath)
