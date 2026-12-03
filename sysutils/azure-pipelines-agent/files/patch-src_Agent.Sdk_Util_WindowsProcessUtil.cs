--- src/Agent.Sdk/Util/WindowsProcessUtil.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Sdk/Util/WindowsProcessUtil.cs
@@ -14,32 +14,7 @@ namespace Microsoft.VisualStudio.Services.Agent.Util
     {
         internal static ProcessInfo GetParentProcessInformation(int processId)
         {
-            using var query = new ManagementObjectSearcher($"SELECT ParentProcessId FROM Win32_Process WHERE ProcessId={processId}");
-
-            using ManagementObjectCollection queryResult = query.Get();
-
-            using ManagementObject foundProcess = queryResult.OfType<ManagementObject>().FirstOrDefault();
-
-            if (foundProcess == null)
-            {
-                return null;
-            }
-
-            int parentProcessId = (int)(uint)foundProcess["ParentProcessId"];
-
-            try
-            {
-                using var parentProcess = Process.GetProcessById(parentProcessId);
-                return new(parentProcess.Id, parentProcess.ProcessName);
-            }
-            catch (InvalidOperationException)
-            {
-                return null;
-            }
-            catch (ArgumentException)
-            {
-                return null;
-            }
+            return null;
         }
 
         internal static List<ProcessInfo> GetProcessList()
