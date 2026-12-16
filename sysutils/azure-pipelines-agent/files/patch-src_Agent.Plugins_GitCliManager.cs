--- src/Agent.Plugins/GitCliManager.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Plugins/GitCliManager.cs
@@ -187,11 +187,11 @@ namespace Agent.Plugins.Repository
         }
 
         // git init <LocalDir>
-        public async Task<int> GitInit(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitInit(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug($"Init git repository at: {repositoryPath}.");
             string repoRootEscapeSpace = StringUtil.Format(@"""{0}""", repositoryPath.Replace(@"""", @"\"""));
-            return await ExecuteGitCommandAsync(context, repositoryPath, "init", StringUtil.Format($"{repoRootEscapeSpace}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "init", StringUtil.Format($"{repoRootEscapeSpace}"));
         }
 
         // git fetch --tags --prune --progress --no-recurse-submodules [--depth=15] origin [+refs/pull/*:refs/remote/pull/*]
@@ -342,20 +342,21 @@ namespace Agent.Plugins.Repository
             }
             else
             {
-                return await ExecuteGitCommandAsync(context, repositoryPath, "sparse-checkout set", useConeMode ? directories : patterns, cancellationToken);
+                var ret = await ExecuteGitCommandAsync(context, repositoryPath, "sparse-checkout set", useConeMode ? directories : patterns, cancellationToken);
+                return ret;
             }
         }
 
         // git sparse-checkout disable
-        public async Task<int> GitSparseCheckoutDisable(AgentTaskPluginExecutionContext context, string repositoryPath, CancellationToken cancellationToken)
+        public Task<int> GitSparseCheckoutDisable(AgentTaskPluginExecutionContext context, string repositoryPath, CancellationToken cancellationToken)
         {
             context.Debug($"Sparse checkout disable");
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "sparse-checkout disable", string.Empty, cancellationToken);
+            return ExecuteGitCommandAsync(context, repositoryPath, "sparse-checkout disable", string.Empty, cancellationToken);
         }
 
         // git checkout -f --progress <commitId/branch>
-        public async Task<int> GitCheckout(AgentTaskPluginExecutionContext context, string repositoryPath, string committishOrBranchSpec, string additionalCommandLine, CancellationToken cancellationToken)
+        public Task<int> GitCheckout(AgentTaskPluginExecutionContext context, string repositoryPath, string committishOrBranchSpec, string additionalCommandLine, CancellationToken cancellationToken)
         {
             context.Debug($"Checkout {committishOrBranchSpec}.");
 
@@ -370,11 +371,11 @@ namespace Agent.Plugins.Repository
                 options = StringUtil.Format("--force {0}", committishOrBranchSpec);
             }
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "checkout", options, additionalCommandLine, cancellationToken);
+            return ExecuteGitCommandAsync(context, repositoryPath, "checkout", options, additionalCommandLine, cancellationToken);
         }
 
         // git clean -ffdx
-        public async Task<int> GitClean(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitClean(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug($"Delete untracked files/folders for repository at {repositoryPath}.");
 
@@ -389,39 +390,39 @@ namespace Agent.Plugins.Repository
                 options = "-fdx";
             }
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "clean", options);
+            return ExecuteGitCommandAsync(context, repositoryPath, "clean", options);
         }
 
         // git reset --hard HEAD
-        public async Task<int> GitReset(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitReset(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug($"Undo any changes to tracked files in the working tree for repository at {repositoryPath}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "reset", "--hard HEAD");
+            return ExecuteGitCommandAsync(context, repositoryPath, "reset", "--hard HEAD");
         }
 
         // get remote set-url <origin> <url>
-        public async Task<int> GitRemoteAdd(AgentTaskPluginExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
+        public Task<int> GitRemoteAdd(AgentTaskPluginExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
         {
             context.Debug($"Add git remote: {remoteName} to url: {remoteUrl} for repository under: {repositoryPath}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"add {remoteName} {remoteUrl}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"add {remoteName} {remoteUrl}"));
         }
 
         // get remote set-url <origin> <url>
-        public async Task<int> GitRemoteSetUrl(AgentTaskPluginExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
+        public Task<int> GitRemoteSetUrl(AgentTaskPluginExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
         {
             context.Debug($"Set git fetch url to: {remoteUrl} for remote: {remoteName}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"set-url {remoteName} {remoteUrl}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"set-url {remoteName} {remoteUrl}"));
         }
 
         // get remote set-url --push <origin> <url>
-        public async Task<int> GitRemoteSetPushUrl(AgentTaskPluginExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
+        public Task<int> GitRemoteSetPushUrl(AgentTaskPluginExecutionContext context, string repositoryPath, string remoteName, string remoteUrl)
         {
             context.Debug($"Set git push url to: {remoteUrl} for remote: {remoteName}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"set-url --push {remoteName} {remoteUrl}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "remote", StringUtil.Format($"set-url --push {remoteName} {remoteUrl}"));
         }
 
         // git submodule foreach --recursive "git clean -ffdx"
-        public async Task<int> GitSubmoduleClean(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitSubmoduleClean(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug($"Delete untracked files/folders for submodules at {repositoryPath}.");
 
@@ -436,18 +437,18 @@ namespace Agent.Plugins.Repository
                 options = "-fdx";
             }
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "submodule", $"foreach --recursive \"git clean {options}\"");
+            return ExecuteGitCommandAsync(context, repositoryPath, "submodule", $"foreach --recursive \"git clean {options}\"");
         }
 
         // git submodule foreach --recursive "git reset --hard HEAD"
-        public async Task<int> GitSubmoduleReset(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitSubmoduleReset(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug($"Undo any changes to tracked files in the working tree for submodules at {repositoryPath}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "submodule", "foreach --recursive \"git reset --hard HEAD\"");
+            return ExecuteGitCommandAsync(context, repositoryPath, "submodule", "foreach --recursive \"git reset --hard HEAD\"");
         }
 
         // git submodule update --init --force [--depth=15] [--recursive]
-        public async Task<int> GitSubmoduleUpdate(AgentTaskPluginExecutionContext context, string repositoryPath, int fetchDepth, IEnumerable<string> filters, string additionalCommandLine, bool recursive, CancellationToken cancellationToken)
+        public Task<int> GitSubmoduleUpdate(AgentTaskPluginExecutionContext context, string repositoryPath, int fetchDepth, IEnumerable<string> filters, string additionalCommandLine, bool recursive, CancellationToken cancellationToken)
         {
             context.Debug("Update the registered git submodules.");
             string options = "update --init --force";
@@ -465,11 +466,11 @@ namespace Agent.Plugins.Repository
                 options = options + " --recursive";
             }
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "submodule", options, additionalCommandLine, cancellationToken);
+            return ExecuteGitCommandAsync(context, repositoryPath, "submodule", options, additionalCommandLine, cancellationToken);
         }
 
         // git submodule sync [--recursive]
-        public async Task<int> GitSubmoduleSync(AgentTaskPluginExecutionContext context, string repositoryPath, bool recursive, CancellationToken cancellationToken)
+        public Task<int> GitSubmoduleSync(AgentTaskPluginExecutionContext context, string repositoryPath, bool recursive, CancellationToken cancellationToken)
         {
             context.Debug("Synchronizes submodules' remote URL configuration setting.");
             string options = "sync";
@@ -478,7 +479,7 @@ namespace Agent.Plugins.Repository
                 options = options + " --recursive";
             }
 
-            return await ExecuteGitCommandAsync(context, repositoryPath, "submodule", options, cancellationToken);
+            return ExecuteGitCommandAsync(context, repositoryPath, "submodule", options, cancellationToken);
         }
 
         // git submodule foreach [--recursive] --quiet "printf '%s\n' \"$displaypath\""
@@ -547,10 +548,10 @@ namespace Agent.Plugins.Repository
         }
 
         // git config <key> <value>
-        public async Task<int> GitConfig(AgentTaskPluginExecutionContext context, string repositoryPath, string configKey, string configValue)
+        public Task<int> GitConfig(AgentTaskPluginExecutionContext context, string repositoryPath, string configKey, string configValue)
         {
             context.Debug($"Set git config {configKey} {configValue}");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "config", StringUtil.Format($"{configKey} {configValue}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "config", StringUtil.Format($"{configKey} {configValue}"));
         }
 
         // git config --get-all <key>
@@ -606,77 +607,77 @@ namespace Agent.Plugins.Repository
         }
 
         // git config --unset-all <key>
-        public async Task<int> GitConfigUnset(AgentTaskPluginExecutionContext context, string repositoryPath, string configKey)
+        public Task<int> GitConfigUnset(AgentTaskPluginExecutionContext context, string repositoryPath, string configKey)
         {
             context.Debug($"Unset git config --unset-all {configKey}");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "config", StringUtil.Format($"--unset-all {configKey}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "config", StringUtil.Format($"--unset-all {configKey}"));
         }
 
         // git config -f <file> --unset-all <key>
-        public async Task<int> GitConfigUnsetFile(AgentTaskPluginExecutionContext context, string repositoryPath, string configFilePath, string configKey)
+        public Task<int> GitConfigUnsetFile(AgentTaskPluginExecutionContext context, string repositoryPath, string configFilePath, string configKey)
         {
             context.Debug($"Unset git config -f --unset-all {configKey}");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "config", StringUtil.Format($"-f \"{configFilePath}\" --unset-all {configKey}"));
+            return ExecuteGitCommandAsync(context, repositoryPath, "config", StringUtil.Format($"-f \"{configFilePath}\" --unset-all {configKey}"));
         }
 
         // git config gc.auto 0
-        public async Task<int> GitDisableAutoGC(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitDisableAutoGC(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug("Disable git auto garbage collection.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "config", "gc.auto 0");
+            return ExecuteGitCommandAsync(context, repositoryPath, "config", "gc.auto 0");
         }
 
         // git repack -adfl
-        public async Task<int> GitRepack(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitRepack(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug("Compress .git directory.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "repack", "-adfl");
+            return ExecuteGitCommandAsync(context, repositoryPath, "repack", "-adfl");
         }
 
         // git prune
-        public async Task<int> GitPrune(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitPrune(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug("Delete unreachable objects under .git directory.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "prune", "-v");
+            return ExecuteGitCommandAsync(context, repositoryPath, "prune", "-v");
         }
 
         // git lfs prune
-        public async Task<int> GitLFSPrune(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitLFSPrune(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug("Deletes local copies of LFS files which are old, thus freeing up disk space. Prune operates by enumerating all the locally stored objects, and then deleting any which are not referenced by at least ONE of the following:");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "lfs", "prune");
+            return ExecuteGitCommandAsync(context, repositoryPath, "lfs", "prune");
         }
 
         // git count-objects -v -H
-        public async Task<int> GitCountObjects(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitCountObjects(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug("Inspect .git directory.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "count-objects", "-v -H");
+            return ExecuteGitCommandAsync(context, repositoryPath, "count-objects", "-v -H");
         }
 
         // git lfs install --local
-        public async Task<int> GitLFSInstall(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitLFSInstall(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug("Ensure git-lfs installed.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "lfs", "install --local");
+            return ExecuteGitCommandAsync(context, repositoryPath, "lfs", "install --local");
         }
 
         // git lfs logs last
-        public async Task<int> GitLFSLogs(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitLFSLogs(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             context.Debug("Get git-lfs logs.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "lfs", "logs last");
+            return ExecuteGitCommandAsync(context, repositoryPath, "lfs", "logs last");
         }
 
         // git status
-        public async Task<int> GitStatus(AgentTaskPluginExecutionContext context, string repositoryPath)
+        public Task<int> GitStatus(AgentTaskPluginExecutionContext context, string repositoryPath)
         {
             ArgUtil.NotNull(context, nameof(context));
 
             context.Debug($"Show the working tree status for repository at {repositoryPath}.");
-            return await ExecuteGitCommandAsync(context, repositoryPath, "status", string.Empty);
+            return ExecuteGitCommandAsync(context, repositoryPath, "status", string.Empty);
         }
 
         // git version
