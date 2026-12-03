--- source/memory/memory.cpp.orig	2026-02-27 14:10:30 UTC
+++ source/memory/memory.cpp
@@ -27,6 +27,10 @@
 #include <windows.h>
 #include <wincrypt.h>
 #endif
+#if defined(__FreeBSD__)
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#endif
 
 namespace CppCommon {
 
@@ -56,6 +60,17 @@ int64_t Memory::RamTotal()
 #endif
 }
 
+#if defined(__FreeBSD__)
+static int64_t SysctlPages(const char* name)
+{
+    u_int pages = 0;
+    size_t size = sizeof(pages);
+    if (sysctlbyname(name, &pages, &size, nullptr, 0) != 0)
+        return 0;
+    return pages;
+}
+#endif
+
 int64_t Memory::RamFree()
 {
 #if defined(__APPLE__)
@@ -75,6 +90,10 @@ int64_t Memory::RamFree()
     [[maybe_unused]] int64_t used_mem = (vmstat.active_count + vmstat.inactive_count + vmstat.wire_count) * page_size;
     int64_t free_mem = vmstat.free_count * page_size;
     return free_mem;
+#elif defined(__FreeBSD__)
+int64_t pages = SysctlPages("vm.stats.vm.v_free_count")
+              + SysctlPages("vm.stats.vm.v_inactive_count");
+return pages * sysconf(_SC_PAGESIZE);
 #elif defined(unix) || defined(__unix) || defined(__unix__)
     int64_t pages = sysconf(_SC_AVPHYS_PAGES);
     int64_t page_size = sysconf(_SC_PAGESIZE);
