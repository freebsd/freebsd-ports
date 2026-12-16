--- src/Agent.Plugins/TestFilePublisher/TestFilePublisher.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/TestFilePublisher/TestFilePublisher.cs
@@ -55,6 +55,7 @@ namespace Agent.Plugins.Log.TestFilePublisher
         public async Task InitializeAsync()
         {
             await Task.Run(() => Initialize());
+            return;
         }
 
         public async Task PublishAsync()
@@ -130,9 +131,9 @@ namespace Agent.Plugins.Log.TestFilePublisher
             }
         }
 
-        protected async Task<IEnumerable<string>> FindTestFilesAsync()
+        protected Task<IEnumerable<string>> FindTestFilesAsync()
         {
-            return await _testFileFinder.FindAsync(_pipelineConfig.Patterns);
+            return _testFileFinder.FindAsync(_pipelineConfig.Patterns);
         }
 
         private void Initialize()
