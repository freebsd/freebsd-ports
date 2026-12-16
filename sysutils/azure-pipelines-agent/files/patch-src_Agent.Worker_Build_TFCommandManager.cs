--- src/Agent.Worker/Build/TFCommandManager.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/Build/TFCommandManager.cs
@@ -68,6 +68,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         {
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, "vc", "get", $"/version:{SourceVersion}", "/recursive", "/overwrite", localPath);
+            return;
         }
 
         public string ResolvePath(string serverPath)
@@ -85,7 +86,10 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         //
         // The current approach taken is: allow the exception to bubble. The TfsVCSourceProvider
         // will catch the exception, log it as a warning, throw away the workspace, and re-clone.
-        public async Task ScorchAsync() => await RunCommandAsync(FormatTags.OmitCollectionUrl, "vc", "scorch", SourcesDirectory, "/recursive", "/diff", "/unmapped");
+        public async Task ScorchAsync() {
+            await RunCommandAsync(FormatTags.OmitCollectionUrl, "vc", "scorch", SourcesDirectory, "/recursive", "/diff", "/unmapped");
+            return;
+        }
 
         public void SetupProxy(string proxyUrl, string proxyUsername, string proxyPassword)
         {
@@ -246,18 +250,21 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         {
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, "vc", "undo", "/recursive", localPath);
+            return;
         }
 
         public async Task UnshelveAsync(string shelveset)
         {
             ArgUtil.NotNullOrEmpty(shelveset, nameof(shelveset));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, "vc", "unshelve", shelveset);
+            return;
         }
 
         public async Task WorkfoldCloakAsync(string serverPath)
         {
             ArgUtil.NotNullOrEmpty(serverPath, nameof(serverPath));
             await RunCommandAsync("vc", "workfold", "/cloak", $"/workspace:{WorkspaceName}", serverPath);
+            return;
         }
 
         public async Task WorkfoldMapAsync(string serverPath, string localPath)
@@ -265,18 +272,21 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             ArgUtil.NotNullOrEmpty(serverPath, nameof(serverPath));
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync("vc", "workfold", "/map", $"/workspace:{WorkspaceName}", serverPath, localPath);
+            return;
         }
 
         public async Task WorkfoldUnmapAsync(string serverPath)
         {
             ArgUtil.NotNullOrEmpty(serverPath, nameof(serverPath));
             await RunCommandAsync("vc", "workfold", "/unmap", $"/workspace:{WorkspaceName}", serverPath);
+            return;
         }
 
         public async Task WorkspaceDeleteAsync(ITfsVCWorkspace workspace)
         {
             ArgUtil.NotNull(workspace, nameof(workspace));
             await RunCommandAsync("vc", "workspace", "/delete", $"{workspace.Name};{workspace.Owner}");
+            return;
         }
 
         public async Task WorkspaceNewAsync()
@@ -327,6 +337,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         {
             ArgUtil.NotNull(workspace, nameof(workspace));
             await RunCommandAsync("vc", "workspace", $"/remove:{workspace.Name};{workspace.Owner}");
+            return;
         }
     }
 
