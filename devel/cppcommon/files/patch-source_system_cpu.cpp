--- source/system/cpu.cpp.orig	2026-02-27 14:10:30 UTC
+++ source/system/cpu.cpp
@@ -17,6 +17,10 @@
 #include <fstream>
 #include <regex>
 #include <set>
+#if defined(__FreeBSD__)
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#endif
 #elif defined(_WIN32) || defined(_WIN64)
 #include <windows.h>
 #endif
@@ -58,6 +62,13 @@ std::string CPU::Architecture()
         return result;
 
     return "<unknown>";
+#elif defined(__FreeBSD__)
+    char result[1024];
+    size_t size = sizeof(result);
+    if (sysctlbyname("hw.model", result, &size, nullptr, 0) == 0)
+        return result;
+
+    return "<unknown>";
 #elif defined(unix) || defined(__unix) || defined(__unix__)
     static std::regex pattern("model name(.*): (.*)");
 
@@ -144,6 +155,18 @@ std::pair<int, int> CPU::TotalCores()
         physical = -1;
 
     return std::make_pair(logical, physical);
+#elif defined(__FreeBSD__)
+    int logical = 0;
+    size_t logical_size = sizeof(logical);
+    if (sysctlbyname("hw.ncpu", &logical, &logical_size, nullptr, 0) != 0)
+        logical = -1;
+
+    int physical = 0;
+    size_t physical_size = sizeof(physical);
+    if (sysctlbyname("kern.smp.cores", &physical, &physical_size, nullptr, 0) != 0)
+        physical = logical;
+
+    return std::make_pair(logical, physical);
 #elif defined(unix) || defined(__unix) || defined(__unix__)
     static std::regex pattern("core id(.*): (.*)");
 
@@ -230,6 +253,22 @@ int64_t CPU::ClockSpeed()
     size_t clockrate_size = sizeof(clockrate);
     if ((sysctlbyname("hw.tbfrequency", &frequency, &frequency_size, NULL, 0) == 0) && (sysctlbyname("kern.clockrate", &clockrate, &clockrate_size, NULL, 0) == 0)) 
         return frequency * clockrate.hz;
+
+    return -1;
+#elif defined(__FreeBSD__)
+    uint64_t tsc = 0;
+    size_t tsc_size = sizeof(tsc);
+    if ((sysctlbyname("machdep.tsc_freq", &tsc, &tsc_size, nullptr, 0) == 0) && (tsc > 0))
+        return (int64_t)tsc;
+
+    int mhz = 0;
+    size_t mhz_size = sizeof(mhz);
+    if ((sysctlbyname("hw.clockrate", &mhz, &mhz_size, nullptr, 0) == 0) && (mhz > 0))
+        return (int64_t)mhz * 1000000;
+
+    mhz_size = sizeof(mhz);
+    if ((sysctlbyname("dev.cpu.0.freq", &mhz, &mhz_size, nullptr, 0) == 0) && (mhz > 0))
+        return (int64_t)mhz * 1000000;
 
     return -1;
 #elif defined(unix) || defined(__unix) || defined(__unix__)
