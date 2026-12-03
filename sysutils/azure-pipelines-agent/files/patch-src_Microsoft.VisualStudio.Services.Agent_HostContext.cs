--- src/Microsoft.VisualStudio.Services.Agent/HostContext.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Microsoft.VisualStudio.Services.Agent/HostContext.cs
@@ -473,6 +473,7 @@ namespace Microsoft.VisualStudio.Services.Agent
         public async Task Delay(TimeSpan delay, CancellationToken cancellationToken)
         {
             await Task.Delay(delay, cancellationToken);
+            return;
         }
 
         /// <summary>
