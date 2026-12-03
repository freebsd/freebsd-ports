--- src/Agent.Plugins/TFCliManager.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/TFCliManager.cs
@@ -71,6 +71,7 @@ namespace Agent.Plugins.Repository
         {
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, quiet, RetriesOnFailure, "vc", "get", $"/version:{SourceVersion}", "/recursive", "/overwrite", localPath);
+            return;
         }
 
         public string ResolvePath(string serverPath)
@@ -88,7 +89,11 @@ namespace Agent.Plugins.Repository
         //
         // The current approach taken is: allow the exception to bubble. The TfsVCSourceProvider
         // will catch the exception, log it as a warning, throw away the workspace, and re-clone.
-        public async Task ScorchAsync() => await RunCommandAsync(FormatTags.OmitCollectionUrl, "vc", "scorch", SourcesDirectory, "/recursive", "/diff", "/unmapped");
+        public async Task ScorchAsync()
+        {
+            await RunCommandAsync(FormatTags.OmitCollectionUrl, "vc", "scorch", SourcesDirectory, "/recursive", "/diff", "/unmapped");
+            return;
+        }
 
         public void SetupProxy(string proxyUrl, string proxyUsername, string proxyPassword)
         {
@@ -249,18 +254,21 @@ namespace Agent.Plugins.Repository
         {
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, "vc", "undo", "/recursive", localPath);
+            return;
         }
 
         public async Task UnshelveAsync(string shelveset, bool failOnNonZeroExitCode = true)
         {
             ArgUtil.NotNullOrEmpty(shelveset, nameof(shelveset));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, false, failOnNonZeroExitCode, "vc", "unshelve", shelveset);
+            return;
         }
 
         public async Task WorkfoldCloakAsync(string serverPath)
         {
             ArgUtil.NotNullOrEmpty(serverPath, nameof(serverPath));
             await RunCommandAsync(RetriesOnFailure, "vc", "workfold", "/cloak", $"/workspace:{WorkspaceName}", serverPath);
+            return;
         }
 
         public async Task WorkfoldMapAsync(string serverPath, string localPath)
@@ -268,18 +276,21 @@ namespace Agent.Plugins.Repository
             ArgUtil.NotNullOrEmpty(serverPath, nameof(serverPath));
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync(RetriesOnFailure, "vc", "workfold", "/map", $"/workspace:{WorkspaceName}", serverPath, localPath);
+            return;
         }
 
         public async Task WorkfoldUnmapAsync(string serverPath)
         {
             ArgUtil.NotNullOrEmpty(serverPath, nameof(serverPath));
             await RunCommandAsync(RetriesOnFailure, "vc", "workfold", "/unmap", $"/workspace:{WorkspaceName}", serverPath);
+            return;
         }
 
         public async Task WorkspaceDeleteAsync(ITfsVCWorkspace workspace)
         {
             ArgUtil.NotNull(workspace, nameof(workspace));
             await RunCommandAsync("vc", "workspace", "/delete", $"{workspace.Name};{workspace.Owner}");
+            return;
         }
 
         public async Task WorkspaceNewAsync()
@@ -329,6 +340,7 @@ namespace Agent.Plugins.Repository
         {
             ArgUtil.NotNull(workspace, nameof(workspace));
             await RunCommandAsync("vc", "workspace", $"/remove:{workspace.Name};{workspace.Owner}");
+            return;
         }
     }
 
