--- src/Agent.Plugins/TestFilePublisher/Finder/TestFileFinder.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/TestFilePublisher/Finder/TestFileFinder.cs
@@ -17,9 +17,9 @@ namespace Agent.Plugins.Log.TestFilePublisher
             _searchFolders = searchFolders;
         }
 
-        public async Task<IEnumerable<string>> FindAsync(IList<string> patterns)
+        public Task<IEnumerable<string>> FindAsync(IList<string> patterns)
         {
-            return await Task.Run(() => Find(patterns));
+            return Task.Run(() => Find(patterns));
         }
 
         protected virtual IEnumerable<string> GetFiles(string path, string[] searchPatterns, SearchOption searchOption = SearchOption.AllDirectories)
