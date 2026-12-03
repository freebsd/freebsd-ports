--- src/Test/L0/Plugin/LogPluginHostL0.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Test/L0/Plugin/LogPluginHostL0.cs
@@ -105,6 +105,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Tests.
             {
                 context.Output("BLOCK");
                 await Task.Delay(TimeSpan.FromMilliseconds(-1));
+                return;
             }
         }
 
