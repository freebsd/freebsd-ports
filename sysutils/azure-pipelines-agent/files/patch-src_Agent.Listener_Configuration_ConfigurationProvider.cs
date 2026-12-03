--- src/Agent.Listener/Configuration/ConfigurationProvider.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Listener/Configuration/ConfigurationProvider.cs
@@ -124,6 +124,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Listen
             ArgUtil.NotNull(agentSettings, nameof(agentSettings));
             _term.WriteLine(StringUtil.Loc("ConnectingToServer"));
             await _agentServer.ConnectAsync(new Uri(agentSettings.ServerUrl), creds);
+            return;
         }
 
         public async Task<TaskAgent> GetAgentAsync(AgentSettings agentSettings)
