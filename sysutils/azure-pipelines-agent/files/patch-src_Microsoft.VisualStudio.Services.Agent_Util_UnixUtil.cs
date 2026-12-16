--- src/Microsoft.VisualStudio.Services.Agent/Util/UnixUtil.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Microsoft.VisualStudio.Services.Agent/Util/UnixUtil.cs
@@ -30,12 +30,14 @@ namespace Microsoft.VisualStudio.Services.Agent.Util
         {
             Trace.Entering();
             await ExecAsync(HostContext.GetDirectory(WellKnownDirectory.Root), "chmod", $"{mode} \"{file}\"");
+            return;
         }
 
         public async Task ChownAsync(string owner, string group, string file)
         {
             Trace.Entering();
             await ExecAsync(HostContext.GetDirectory(WellKnownDirectory.Root), "chown", $"{owner}:{group} \"{file}\"");
+            return;
         }
 
         public async Task ExecAsync(string workingDirectory, string toolName, string argLine)
