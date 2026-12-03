--- src/Agent.Plugins/SvnCliManager.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/SvnCliManager.cs
@@ -426,6 +426,7 @@ namespace Agent.Plugins.Repository
                 "--revision", mapping.Revision,
                 "--depth", ToDepthArgument(mapping.Depth),
                 mapping.IgnoreExternals ? "--ignore-externals" : null);
+            return;
         }
 
         /// <summary>
@@ -444,6 +445,7 @@ namespace Agent.Plugins.Repository
                 "--revision", mapping.Revision,
                 "--depth", ToDepthArgument(mapping.Depth),
                 mapping.IgnoreExternals ? "--ignore-externals" : null);
+            return;
         }
 
         /// <summary>
@@ -461,6 +463,7 @@ namespace Agent.Plugins.Repository
                 "--revision", mapping.Revision,
                 "--depth", ToDepthArgument(mapping.Depth),
                 mapping.IgnoreExternals ? "--ignore-externals" : null);
+            return;
         }
 
         private string BuildSvnUri(string serverPath)
