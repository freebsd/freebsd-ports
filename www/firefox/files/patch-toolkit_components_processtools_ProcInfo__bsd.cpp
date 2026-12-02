commit 43bf2f796d3a8a72a7a0942d13d4d5e3d5a480cd
Author: Christoph Moench-Tegeder <cmt@FreeBSD.org>

    Implement GetCurrentProcessMemoryUsage() for FreeBSD

diff --git toolkit/components/processtools/ProcInfo_bsd.cpp toolkit/components/processtools/ProcInfo_bsd.cpp
index 67b61b89d619..a3ee73ac8f0d 100644
--- toolkit/components/processtools/ProcInfo_bsd.cpp
+++ toolkit/components/processtools/ProcInfo_bsd.cpp
@@ -9,11 +9,18 @@
 #include "nsMemoryReporterManager.h"
 #include "nsWhitespaceTokenizer.h"
 
+#ifdef __FreeBSD__
+#include <kvm.h>
+#include <fcntl.h>
+#include <paths.h>
+#endif
+
 #include <sys/types.h>
 #include <sys/sysctl.h>
 #include <cerrno>
 #include <unistd.h>
 #ifdef __FreeBSD__
+#  include <sys/param.h>
 #  include <sys/user.h>
 #endif
 
@@ -34,7 +41,26 @@ nsresult GetCpuTimeSinceProcessStartInMs(uint64_t* aResult) {
 }
 
 nsresult GetCurrentProcessMemoryUsage(uint64_t* aResult) {
+#ifdef __FreeBSD__
+  int n = 0;
+  int pagesize;
+  kvm_t *kd;
+  struct kinfo_proc *kip;
+
+  kd = kvm_open(NULL, _PATH_DEVNULL, NULL, O_RDONLY, "kvm_open");
+  if(kd == NULL) {
+    return NS_ERROR_FAILURE;
+  }
+  kip = kvm_getprocs(kd, KERN_PROC_PID, getpid(), &n);
+  kvm_close(kd);
+  if(kip == NULL || n != 1) {
+    return NS_ERROR_FAILURE;
+  }
+  *aResult = uint64_t(kip->ki_rssize) * getpagesize();
+  return NS_OK;
+#else
   return NS_ERROR_NOT_IMPLEMENTED;
+#endif
 }
 
 nsresult GetGpuTimeSinceProcessStartInMs(uint64_t* aResult) {
diff --git toolkit/components/processtools/moz.build toolkit/components/processtools/moz.build
index 60da6f23706a..5c3d6c28d96b 100644
--- toolkit/components/processtools/moz.build
+++ toolkit/components/processtools/moz.build
@@ -43,6 +43,8 @@ if toolkit == "gtk" or toolkit == "android":
         UNIFIED_SOURCES += ["ProcInfo_solaris.cpp"]
     else:
         UNIFIED_SOURCES += ["ProcInfo_linux.cpp"]
+    if CONFIG["OS_TARGET"] == "FreeBSD":
+        OS_LIBS += [ "kvm" ]
 elif toolkit == "windows":
     EXPORTS.mozilla += [
         "CpuInfo.h",
