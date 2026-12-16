--- src/Agent.Worker/Container/DockerCommandManager.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/Container/DockerCommandManager.cs
@@ -94,7 +94,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             return new DockerVersion(serverVersion, clientVersion);
         }
 
-        public async Task<int> DockerLogin(IExecutionContext context, string server, string username, string password)
+        public Task<int> DockerLogin(IExecutionContext context, string server, string username, string password)
         {
             ArgUtil.NotNull(context, nameof(context));
             ArgUtil.NotNull(server, nameof(server));
@@ -110,25 +110,25 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             );
 
             const string command = "Docker login";
-            return await ExecuteDockerCommandAsyncWithRetries(context, action, command);
+            return ExecuteDockerCommandAsyncWithRetries(context, action, command);
         }
 
-        public async Task<int> DockerLogout(IExecutionContext context, string server)
+        public Task<int> DockerLogout(IExecutionContext context, string server)
         {
             ArgUtil.NotNull(context, nameof(context));
             ArgUtil.NotNull(server, nameof(server));
 
-            return await ExecuteDockerCommandAsync(context, "logout", $"{server}", context.CancellationToken);
+            return ExecuteDockerCommandAsync(context, "logout", $"{server}", context.CancellationToken);
         }
 
-        public async Task<int> DockerPull(IExecutionContext context, string image)
+        public Task<int> DockerPull(IExecutionContext context, string image)
         {
             ArgUtil.NotNull(context, nameof(context));
             ArgUtil.NotNull(image, nameof(image));
 
             var action = new Func<Task<int>>(async () => await ExecuteDockerCommandAsync(context, "pull", image, context.CancellationToken));
             const string command = "Docker pull";
-            return await ExecuteDockerCommandAsyncWithRetries(context, action, command);
+            return ExecuteDockerCommandAsyncWithRetries(context, action, command);
         }
 
         public async Task<string> DockerCreate(IExecutionContext context, ContainerInfo container)
@@ -187,7 +187,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             return outputStrings.FirstOrDefault();
         }
 
-        public async Task<int> DockerStart(IExecutionContext context, string containerId)
+        public Task<int> DockerStart(IExecutionContext context, string containerId)
         {
             ArgUtil.NotNull(context, nameof(context));
             ArgUtil.NotNull(containerId, nameof(containerId));
@@ -196,41 +196,41 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
             {
                 var action = new Func<Task<int>>(async () => await ExecuteDockerCommandAsync(context, "start", containerId, context.CancellationToken));
                 const string command = "Docker start";
-                return await ExecuteDockerCommandAsyncWithRetries(context, action, command);
+                return ExecuteDockerCommandAsyncWithRetries(context, action, command);
             }
             // Use the new helper for start with retries and running-state checks
-            return await ExecuteDockerStartWithRetriesAndCheck(context, containerId);
+            return ExecuteDockerStartWithRetriesAndCheck(context, containerId);
         }
 
-        public async Task<int> DockerRemove(IExecutionContext context, string containerId)
+        public Task<int> DockerRemove(IExecutionContext context, string containerId)
         {
             ArgUtil.NotNull(context, nameof(context));
             ArgUtil.NotNull(containerId, nameof(containerId));
 
-            return await ExecuteDockerCommandAsync(context, "rm", $"--force {containerId}", context.CancellationToken);
+            return ExecuteDockerCommandAsync(context, "rm", $"--force {containerId}", context.CancellationToken);
         }
 
-        public async Task<int> DockerLogs(IExecutionContext context, string containerId)
+        public Task<int> DockerLogs(IExecutionContext context, string containerId)
         {
             ArgUtil.NotNull(context, nameof(context));
             ArgUtil.NotNull(containerId, nameof(containerId));
 
-            return await ExecuteDockerCommandAsync(context, "logs", $"--details {containerId}", context.CancellationToken);
+            return ExecuteDockerCommandAsync(context, "logs", $"--details {containerId}", context.CancellationToken);
         }
 
-        public async Task<List<string>> GetDockerLogs(IExecutionContext context, string containerId)
+        public Task<List<string>> GetDockerLogs(IExecutionContext context, string containerId)
         {
             ArgUtil.NotNull(context, nameof(context));
             ArgUtil.NotNull(containerId, nameof(containerId));
 
-            return await ExecuteDockerCommandAsync(context, "logs", $"--details {containerId}");
+            return ExecuteDockerCommandAsync(context, "logs", $"--details {containerId}");
         }
 
-        public async Task<List<string>> DockerPS(IExecutionContext context, string options)
+        public Task<List<string>> DockerPS(IExecutionContext context, string options)
         {
             ArgUtil.NotNull(context, nameof(context));
 
-            return await ExecuteDockerCommandAsync(context, "ps", options);
+            return ExecuteDockerCommandAsync(context, "ps", options);
         }
 
         public async Task<int> DockerNetworkCreate(IExecutionContext context, string network)
@@ -274,35 +274,36 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 options += $" {additionalNetworCreateOptions}";
             }
 
-            return await ExecuteDockerCommandAsync(context, "network", options, context.CancellationToken);
+            var ret = await ExecuteDockerCommandAsync(context, "network", options, context.CancellationToken);
+            return ret;
         }
 
-        public async Task<int> DockerNetworkRemove(IExecutionContext context, string network)
+        public Task<int> DockerNetworkRemove(IExecutionContext context, string network)
         {
             ArgUtil.NotNull(context, nameof(context));
             ArgUtil.NotNull(network, nameof(network));
 
-            return await ExecuteDockerCommandAsync(context, "network", $"rm {network}", context.CancellationToken);
+            return ExecuteDockerCommandAsync(context, "network", $"rm {network}", context.CancellationToken);
         }
 
-        public async Task<int> DockerNetworkPrune(IExecutionContext context)
+        public Task<int> DockerNetworkPrune(IExecutionContext context)
         {
             ArgUtil.NotNull(context, nameof(context));
 
-            return await ExecuteDockerCommandAsync(context, "network", $"prune --force --filter \"label={DockerInstanceLabel}\"", context.CancellationToken);
+            return ExecuteDockerCommandAsync(context, "network", $"prune --force --filter \"label={DockerInstanceLabel}\"", context.CancellationToken);
         }
 
-        public async Task<int> DockerExec(IExecutionContext context, string containerId, string options, string command)
+        public Task<int> DockerExec(IExecutionContext context, string containerId, string options, string command)
         {
             ArgUtil.NotNull(context, nameof(context));
             ArgUtil.NotNull(containerId, nameof(containerId));
             ArgUtil.NotNull(options, nameof(options));
             ArgUtil.NotNull(command, nameof(command));
 
-            return await ExecuteDockerCommandAsync(context, "exec", $"{options} {containerId} {command}", context.CancellationToken);
+            return ExecuteDockerCommandAsync(context, "exec", $"{options} {containerId} {command}", context.CancellationToken);
         }
 
-        public async Task<int> DockerExec(IExecutionContext context, string containerId, string options, string command, List<string> output)
+        public Task<int> DockerExec(IExecutionContext context, string containerId, string options, string command, List<string> output)
         {
             ArgUtil.NotNull(output, nameof(output));
 
@@ -333,7 +334,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
                 }
             };
 
-            return await processInvoker.ExecuteAsync(
+            return processInvoker.ExecuteAsync(
                             workingDirectory: HostContext.GetDirectory(WellKnownDirectory.Work),
                             fileName: DockerPath,
                             arguments: arg,
