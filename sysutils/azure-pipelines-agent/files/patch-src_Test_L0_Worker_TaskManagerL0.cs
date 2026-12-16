--- src/Test/L0/Worker/TaskManagerL0.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Test/L0/Worker/TaskManagerL0.cs
@@ -359,6 +359,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Tests.
         public async Task PreservesTaskZipTaskWhenInSignatureVerification()
         {
             await PreservesTaskZipTask(signatureVerification: true);
+            return;
         }
 
         [Fact]
@@ -367,6 +368,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Tests.
         public async Task PreservesTaskZipTaskWhenAlwaysExtractTask()
         {
             await PreservesTaskZipTask(alwaysExtractTask: true);
+            return;
         }
 
         // TODO: Add test for Extract
