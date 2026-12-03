--- src/Agent.Worker/Build/TeeCommandManager.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/Build/TeeCommandManager.cs
@@ -37,12 +37,14 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         public async Task EulaAsync()
         {
             await RunCommandAsync(FormatTags.All, "eula", "-accept");
+            return;
         }
 
         public async Task GetAsync(string localPath)
         {
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, "get", $"-version:{SourceVersion}", "-recursive", "-overwrite", localPath);
+            return;
         }
 
         public string ResolvePath(string serverPath)
@@ -227,18 +229,21 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         {
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, "undo", "-recursive", localPath);
+            return;
         }
 
         public async Task UnshelveAsync(string shelveset)
         {
             ArgUtil.NotNullOrEmpty(shelveset, nameof(shelveset));
             await RunCommandAsync("unshelve", "-format:detailed", $"-workspace:{WorkspaceName}", shelveset);
+            return;
         }
 
         public async Task WorkfoldCloakAsync(string serverPath)
         {
             ArgUtil.NotNullOrEmpty(serverPath, nameof(serverPath));
             await RunCommandAsync("workfold", "-cloak", $"-workspace:{WorkspaceName}", serverPath);
+            return;
         }
 
         public async Task WorkfoldMapAsync(string serverPath, string localPath)
@@ -246,6 +251,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             ArgUtil.NotNullOrEmpty(serverPath, nameof(serverPath));
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync("workfold", "-map", $"-workspace:{WorkspaceName}", serverPath, localPath);
+            return;
         }
 
         public Task WorkfoldUnmapAsync(string serverPath)
@@ -257,11 +263,13 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         {
             ArgUtil.NotNull(workspace, nameof(workspace));
             await RunCommandAsync("workspace", "-delete", $"{workspace.Name};{workspace.Owner}");
+            return;
         }
 
         public async Task WorkspaceNewAsync()
         {
             await RunCommandAsync("workspace", "-new", "-location:local", "-permission:Public", WorkspaceName);
+            return;
         }
 
         public async Task<ITfsVCWorkspace[]> WorkspacesAsync(bool matchWorkspaceNameOnAnyComputer = false)
@@ -313,6 +321,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         {
             ArgUtil.NotNull(workspace, nameof(workspace));
             await RunCommandAsync("workspace", $"-remove:{workspace.Name};{workspace.Owner}");
+            return;
         }
 
         private static string ExtractXml(string output)
