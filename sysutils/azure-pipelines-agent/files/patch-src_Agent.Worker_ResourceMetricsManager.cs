--- src/Agent.Worker/ResourceMetricsManager.cs.orig	2026-11-30 16:21:49 UTC
+++ src/Agent.Worker/ResourceMetricsManager.cs
@@ -165,23 +165,6 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
 
             try
             {
-                if (PlatformUtil.RunningOnWindows)
-                {
-                    await Task.Run(() =>
-                    {
-                        using var query = new ManagementObjectSearcher("SELECT PercentIdleTime FROM Win32_PerfFormattedData_PerfOS_Processor WHERE Name=\"_Total\"");
-
-                        ManagementObject cpuInfo = query.Get().OfType<ManagementObject>().FirstOrDefault() ?? throw new Exception("Failed to execute WMI query");
-                        var cpuInfoIdle = Convert.ToDouble(cpuInfo["PercentIdleTime"]);
-
-                        lock (_cpuInfoLock)
-                        {
-                            _cpuInfo.Updated = DateTime.Now;
-                            _cpuInfo.Usage = 100 - cpuInfoIdle;
-                        }
-                    }, cancellationToken);
-                }
-
                 if (PlatformUtil.RunningOnLinux)
                 {
                     List<float[]> samples = new();
@@ -375,25 +358,6 @@ namespace Microsoft.VisualStudio.Services.Agent.Worker
 
             try
             {
-                if (PlatformUtil.RunningOnWindows)
-                {
-                    await Task.Run(() =>
-                    {
-                        using var query = new ManagementObjectSearcher("SELECT FreePhysicalMemory, TotalVisibleMemorySize FROM CIM_OperatingSystem");
-
-                        ManagementObject memoryInfo = query.Get().OfType<ManagementObject>().FirstOrDefault() ?? throw new Exception("Failed to execute WMI query");
-                        var freeMemory = Convert.ToInt64(memoryInfo["FreePhysicalMemory"]);
-                        var totalMemory = Convert.ToInt64(memoryInfo["TotalVisibleMemorySize"]);
-
-                        lock (_memoryInfoLock)
-                        {
-                            _memoryInfo.Updated = DateTime.Now;
-                            _memoryInfo.TotalMemoryMB = totalMemory / 1024;
-                            _memoryInfo.UsedMemoryMB = (totalMemory - freeMemory) / 1024;
-                        }
-                    }, cancellationToken);
-                }
-
                 if (PlatformUtil.RunningOnLinux)
                 {
                     string[] memoryInfo = await File.ReadAllLinesAsync("/proc/meminfo", cancellationToken);
