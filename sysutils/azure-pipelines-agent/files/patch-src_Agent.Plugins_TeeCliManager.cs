--- src/Agent.Plugins/TeeCliManager.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/TeeCliManager.cs
@@ -39,12 +39,14 @@ namespace Agent.Plugins.Repository
         public async Task EulaAsync()
         {
             await RunCommandAsync(FormatTags.All, "eula", "-accept");
+            return;
         }
 
         public async Task GetAsync(string localPath, bool quiet = false)
         {
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, quiet, 3, "get", $"-version:{SourceVersion}", "-recursive", "-overwrite", localPath);
+            return;
         }
 
         public string ResolvePath(string serverPath)
@@ -229,18 +231,21 @@ namespace Agent.Plugins.Repository
         {
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, "undo", "-recursive", localPath);
+            return;
         }
 
         public async Task UnshelveAsync(string shelveset, bool failOnNonZeroExitCode = true)
         {
             ArgUtil.NotNullOrEmpty(shelveset, nameof(shelveset));
             await RunCommandAsync(FormatTags.OmitCollectionUrl, false, failOnNonZeroExitCode, "unshelve", "-format:detailed", $"-workspace:{WorkspaceName}", shelveset);
+            return;
         }
 
         public async Task WorkfoldCloakAsync(string serverPath)
         {
             ArgUtil.NotNullOrEmpty(serverPath, nameof(serverPath));
             await RunCommandAsync(3, "workfold", "-cloak", $"-workspace:{WorkspaceName}", serverPath);
+            return;
         }
 
         public async Task WorkfoldMapAsync(string serverPath, string localPath)
@@ -248,6 +253,7 @@ namespace Agent.Plugins.Repository
             ArgUtil.NotNullOrEmpty(serverPath, nameof(serverPath));
             ArgUtil.NotNullOrEmpty(localPath, nameof(localPath));
             await RunCommandAsync(3, "workfold", "-map", $"-workspace:{WorkspaceName}", serverPath, localPath);
+            return;
         }
 
         public Task WorkfoldUnmapAsync(string serverPath)
@@ -259,11 +265,13 @@ namespace Agent.Plugins.Repository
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
@@ -315,6 +323,7 @@ namespace Agent.Plugins.Repository
         {
             ArgUtil.NotNull(workspace, nameof(workspace));
             await RunCommandAsync("workspace", $"-remove:{workspace.Name};{workspace.Owner}");
+            return;
         }
 
         private static string ExtractXml(string output)
