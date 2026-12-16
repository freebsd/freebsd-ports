--- src/Agent.Listener/Configuration/FeatureFlagProvider.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Listener/Configuration/FeatureFlagProvider.cs
@@ -34,7 +34,7 @@ namespace Agent.Listener.Configuration
     public class FeatureFlagProvider : AgentService, IFeatureFlagProvider
     {
 
-        public async Task<FeatureFlag> GetFeatureFlagAsync(IHostContext context, string featureFlagName,
+        public Task<FeatureFlag> GetFeatureFlagAsync(IHostContext context, string featureFlagName,
             ITraceWriter traceWriter, CancellationToken ctk = default)
         {
             traceWriter.Verbose(nameof(GetFeatureFlagAsync));
@@ -45,7 +45,7 @@ namespace Agent.Listener.Configuration
             var configManager = context.GetService<IConfigurationManager>();
             AgentSettings settings = configManager.LoadSettings();
 
-            return await GetFeatureFlagWithCred(context, featureFlagName, traceWriter, settings, creds, ctk);
+            return GetFeatureFlagWithCred(context, featureFlagName, traceWriter, settings, creds, ctk);
         }
 
         public async Task<FeatureFlag> GetFeatureFlagWithCred(IHostContext context, string featureFlagName,
