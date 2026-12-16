--- src/Microsoft.VisualStudio.Services.Agent/ProcessInvoker.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Microsoft.VisualStudio.Services.Agent/ProcessInvoker.cs
@@ -309,7 +309,7 @@ namespace Microsoft.VisualStudio.Services.Agent
             );
         }
 
-        public async Task<int> ExecuteAsync(
+        public Task<int> ExecuteAsync(
             string workingDirectory,
             string fileName,
             string arguments,
@@ -326,7 +326,7 @@ namespace Microsoft.VisualStudio.Services.Agent
         {
             _invoker.ErrorDataReceived += this.ErrorDataReceived;
             _invoker.OutputDataReceived += this.OutputDataReceived;
-            return await _invoker.ExecuteAsync(
+            return _invoker.ExecuteAsync(
                 workingDirectory: workingDirectory,
                 fileName: fileName,
                 arguments: arguments,
