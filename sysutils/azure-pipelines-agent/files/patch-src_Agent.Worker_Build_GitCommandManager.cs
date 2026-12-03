--- src/Agent.Worker/Build/GitCommandManager.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/Build/GitCommandManager.cs
@@ -253,18 +253,18 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         }
 
         // git init <LocalDir>
-        public async Task<int> GitInit(IExecutionContext context, string repositoryPath)
+        public Task<int> GitInit(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
             ArgUtil.NotNull(repositoryPath, nameof(repositoryPath));
 
             context.Debug($"Init git repository at: {repositoryPath}.");
             string repoRootEscapeSpace = StringUtil.Format(@"""{0}""", repositoryPath.Replace(@"""", @"\"""));
-            return await ExecuteGitCommandAsync(context, repositoryPath, "init", StringUtil.Format($"{repoRootEscapeSpace}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "init", StringUtil.Format($"{repoRootEscapeSpace}"));
         }
 
         // git fetch --tags --prune --progress --no-recurse-submodules [--depth=15] origin [+refs/pull/*:refs/remote/pull/*]
-        public async Task<int> GitFetch(IExecutionContext context, string repositoryPath, string remoteName, int fetchDepth, bool fetchTags, List<string> refSpec, string additionalCommandLine, CancellationToken cancellationToken)
+        public Task<int> GitFetch(IExecutionContext context, string repositoryPath, string remoteName, int fetchDepth, bool fetchTags, List<string> refSpec, string additionalCommandLine, CancellationToken cancellationToken)
         {
             ArgUtil.NotNull(context, nameof(context));
 
@@ -295,7 +295,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             //define options for fetch
             string options = $"{tags} --prune {pruneTags} --progress --no-recurse-submodules {remoteName} {depth} {string.Join(" ", refSpec)}";
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "fetch", options, additionalCommandLine, cancellationToken);
+            return ExecuteGitCommandAsync(context, repositoryPath, "fetch", options, additionalCommandLine, cancellationToken);
         }
 
         // git lfs fetch origin [ref]
@@ -318,11 +318,12 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
 
             // default options for git lfs fetch.
             options = StringUtil.Format($"fetch origin {refSpec}");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "lfs", options, additionalCommandLine, cancellationToken);
+            var ret = await ExecuteGitCommandAsync(context, repositoryPath, "lfs", options, additionalCommandLine, cancellationToken);
+            return ret;
         }
 
         // git checkout -f --progress <commitId/branch>
-        public async Task<int> GitCheckout(IExecutionContext context, string repositoryPath, string committishOrBranchSpec, CancellationToken cancellationToken)
+        public Task<int> GitCheckout(IExecutionContext context, string repositoryPath, string committishOrBranchSpec, CancellationToken cancellationToken)
         {
             ArgUtil.NotNull(context, nameof(context));
 
@@ -339,11 +340,11 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 options = StringUtil.Format("--force {0}", committishOrBranchSpec);
             }
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "checkout", options, cancellationToken);
+            return ExecuteGitCommandAsync(context, repositoryPath, "checkout", options, cancellationToken);
         }
 
         // git clean -ffdx
-        public async Task<int> GitClean(IExecutionContext context, string repositoryPath)
+        public Task<int> GitClean(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
@@ -360,56 +361,56 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 options = "-fdx";
             }
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "clean", options);
+            return ExecuteGitCommandAsync(context, repositoryPath, "clean", options);
         }
 
         // git reset --hard HEAD
-        public async Task<int> GitReset(IExecutionContext context, string repositoryPath)
+        public Task<int> GitReset(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug($"Undo any changes to tracked files in the working tree for repository at {repositoryPath}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "reset", "--hard HEAD");
+            return ExecuteGitCommandAsync(context, repositoryPath, "reset", "--hard HEAD");
         }
 
         // git status
-        public async Task<int> GitStatus(IExecutionContext context, string repositoryPath)
+        public Task<int> GitStatus(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug($"Show the working tree status for repository at {repositoryPath}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "status", string.Empty);
+            return ExecuteGitCommandAsync(context, repositoryPath, "status", string.Empty);
         }
 
         // get remote set-url <origin> <url>
-        public async Task<int> GitRemoteAdd(IExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
+        public Task<int> GitRemoteAdd(IExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug($"Add git remote: {remoteName} to url: {remoteUrl} for repository under: {repositoryPath}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"add {remoteName} {remoteUrl}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"add {remoteName} {remoteUrl}"));
         }
 
         // get remote set-url <origin> <url>
-        public async Task<int> GitRemoteSetUrl(IExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
+        public Task<int> GitRemoteSetUrl(IExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug($"Set git fetch url to: {remoteUrl} for remote: {remoteName}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"set-url {remoteName} {remoteUrl}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"set-url {remoteName} {remoteUrl}"));
         }
 
         // get remote set-url --push <origin> <url>
-        public async Task<int> GitRemoteSetPushUrl(IExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
+        public Task<int> GitRemoteSetPushUrl(IExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug($"Set git push url to: {remoteUrl} for remote: {remoteName}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"set-url --push {remoteName} {remoteUrl}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"set-url --push {remoteName} {remoteUrl}"));
         }
 
         // git submodule foreach --recursive "git clean -ffdx"
-        public async Task<int> GitSubmoduleClean(IExecutionContext context, string repositoryPath)
+        public Task<int> GitSubmoduleClean(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
@@ -426,20 +427,20 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 options = "-fdx";
             }
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "submodule", $"foreach --recursive \"git clean {options}\"");
+            return ExecuteGitCommandAsync(context, repositoryPath, "submodule", $"foreach --recursive \"git clean {options}\"");
         }
 
         // git submodule foreach --recursive "git reset --hard HEAD"
-        public async Task<int> GitSubmoduleReset(IExecutionContext context, string repositoryPath)
+        public Task<int> GitSubmoduleReset(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug($"Undo any changes to tracked files in the working tree for submodules at {repositoryPath}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "submodule", "foreach --recursive \"git reset --hard HEAD\"");
+            return ExecuteGitCommandAsync(context, repositoryPath, "submodule", "foreach --recursive \"git reset --hard HEAD\"");
         }
 
         // git submodule update --init --force [--depth=15] [--recursive]
-        public async Task<int> GitSubmoduleUpdate(IExecutionContext context, string repositoryPath, int fetchDepth, string additionalCommandLine, bool recursive, CancellationToken cancellationToken)
+        public Task<int> GitSubmoduleUpdate(IExecutionContext context, string repositoryPath, int fetchDepth, string additionalCommandLine, bool recursive, CancellationToken cancellationToken)
         {
             ArgUtil.NotNull(context, nameof(context));
 
@@ -454,11 +455,11 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 options = options + " --recursive";
             }
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "submodule", options, additionalCommandLine, cancellationToken);
+            return ExecuteGitCommandAsync(context, repositoryPath, "submodule", options, additionalCommandLine, cancellationToken);
         }
 
         // git submodule sync [--recursive]
-        public async Task<int> GitSubmoduleSync(IExecutionContext context, string repositoryPath, bool recursive, CancellationToken cancellationToken)
+        public Task<int> GitSubmoduleSync(IExecutionContext context, string repositoryPath, bool recursive, CancellationToken cancellationToken)
         {
             ArgUtil.NotNull(context, nameof(context));
 
@@ -469,7 +470,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 options = options + " --recursive";
             }
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "submodule", options, cancellationToken);
+            return ExecuteGitCommandAsync(context, repositoryPath, "submodule", options, cancellationToken);
         }
 
         // git config --get remote.origin.url
@@ -514,12 +515,12 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         }
 
         // git config <key> <value>
-        public async Task<int> GitConfig(IExecutionContext context, string repositoryPath, string configKey, string configValue)
+        public Task<int> GitConfig(IExecutionContext context, string repositoryPath, string configKey, string configValue)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug($"Set git config {configKey} {configValue}");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "config", StringUtil.Format($"{configKey} {configValue}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "config", StringUtil.Format($"{configKey} {configValue}"));
         }
 
         // git config --get-all <key>
@@ -538,75 +539,75 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
         }
 
         // git config --unset-all <key>
-        public async Task<int> GitConfigUnset(IExecutionContext context, string repositoryPath, string configKey)
+        public Task<int> GitConfigUnset(IExecutionContext context, string repositoryPath, string configKey)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug($"Unset git config --unset-all {configKey}");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "config", StringUtil.Format($"--unset-all {configKey}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "config", StringUtil.Format($"--unset-all {configKey}"));
         }
 
         // git config gc.auto 0
-        public async Task<int> GitDisableAutoGC(IExecutionContext context, string repositoryPath)
+        public Task<int> GitDisableAutoGC(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug("Disable git auto garbage collection.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "config", "gc.auto 0");
+            return ExecuteGitCommandAsync(context, repositoryPath, "config", "gc.auto 0");
         }
 
         // git repack -adfl
-        public async Task<int> GitRepack(IExecutionContext context, string repositoryPath)
+        public Task<int> GitRepack(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug("Compress .git directory.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "repack", "-adfl");
+            return ExecuteGitCommandAsync(context, repositoryPath, "repack", "-adfl");
         }
 
         // git prune
-        public async Task<int> GitPrune(IExecutionContext context, string repositoryPath)
+        public Task<int> GitPrune(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug("Delete unreachable objects under .git directory.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "prune", "-v");
+            return ExecuteGitCommandAsync(context, repositoryPath, "prune", "-v");
         }
 
         // git lfs prune
-        public async Task<int> GitLFSPrune(IExecutionContext context, string repositoryPath)
+        public Task<int> GitLFSPrune(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug("Deletes local copies of LFS files which are old, thus freeing up disk space. Prune operates by enumerating all the locally stored objects, and then deleting any which are not referenced by at least ONE of the following:");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "lfs", "prune");
+            return ExecuteGitCommandAsync(context, repositoryPath, "lfs", "prune");
         }
 
         // git count-objects -v -H
-        public async Task<int> GitCountObjects(IExecutionContext context, string repositoryPath)
+        public Task<int> GitCountObjects(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug("Inspect .git directory.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "count-objects", "-v -H");
+            return ExecuteGitCommandAsync(context, repositoryPath, "count-objects", "-v -H");
         }
 
         // git lfs install --local
-        public async Task<int> GitLFSInstall(IExecutionContext context, string repositoryPath)
+        public Task<int> GitLFSInstall(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug("Ensure git-lfs installed.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "lfs", "install --local");
+            return ExecuteGitCommandAsync(context, repositoryPath, "lfs", "install --local");
         }
 
         // git lfs logs last
-        public async Task<int> GitLFSLogs(IExecutionContext context, string repositoryPath)
+        public Task<int> GitLFSLogs(IExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug("Get git-lfs logs.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "lfs", "logs last");
+            return ExecuteGitCommandAsync(context, repositoryPath, "lfs", "logs last");
         }
 
         // git version
@@ -674,7 +675,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
 
             return version;
         }
-        private async Task<int> ExecuteGitCommandAsync(IExecutionContext context, string repoRoot, string command, string options, CancellationToken cancellationToken = default(CancellationToken))
+        private Task<int> ExecuteGitCommandAsync(IExecutionContext context, string repoRoot, string command, string options, CancellationToken cancellationToken = default(CancellationToken))
         {
             string arg = StringUtil.Format($"{command} {options}").Trim();
             context.Command($"git {arg}");
@@ -690,7 +691,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 context.Output(message.Data);
             };
 
-            return await processInvoker.ExecuteAsync(
+            return processInvoker.ExecuteAsync(
                 workingDirectory: repoRoot,
                 fileName: _gitPath,
                 arguments: arg,
@@ -700,7 +701,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 cancellationToken: cancellationToken);
         }
 
-        private async Task<int> ExecuteGitCommandAsync(IExecutionContext context, string repoRoot, string command, string options, IList<string> output)
+        private Task<int> ExecuteGitCommandAsync(IExecutionContext context, string repoRoot, string command, string options, IList<string> output)
         {
             string arg = StringUtil.Format($"{command} {options}").Trim();
             context.Command($"git {arg}");
@@ -728,7 +729,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 }
             };
 
-            return await processInvoker.ExecuteAsync(
+            return processInvoker.ExecuteAsync(
                 workingDirectory: repoRoot,
                 fileName: _gitPath,
                 arguments: arg,
@@ -738,7 +739,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 cancellationToken: default(CancellationToken));
         }
 
-        private async Task<int> ExecuteGitCommandAsync(IExecutionContext context, string repoRoot, string command, string options, string additionalCommandLine, CancellationToken cancellationToken)
+        private Task<int> ExecuteGitCommandAsync(IExecutionContext context, string repoRoot, string command, string options, string additionalCommandLine, CancellationToken cancellationToken)
         {
             string arg = StringUtil.Format($"{additionalCommandLine} {command} {options}").Trim();
             context.Command($"git {arg}");
@@ -754,7 +755,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 context.Output(message.Data);
             };
 
-            return await processInvoker.ExecuteAsync(
+            return processInvoker.ExecuteAsync(
                 workingDirectory: repoRoot,
                 fileName: _gitPath,
                 arguments: arg,
