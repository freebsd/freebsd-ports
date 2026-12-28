--- myutils.cpp.orig	2024-11-11 00:59:52
+++ myutils.cpp
@@ -5,6 +5,7 @@
 #define	MYUTILS_CPP
 #endif
 
+
 #include <time.h>
 #include <stdarg.h>
 #include <sys/stat.h>
@@ -19,6 +20,9 @@
 #include <float.h>
 #include <algorithm>
 #include <stdlib.h>
+#if defined(__FreeBSD__)
+#include <sys/user.h>
+#endif
 
 #ifdef _MSC_VER
 #define WIN32_LEAN_AND_MEAN
@@ -1034,6 +1038,56 @@
 	if (Bytes > g_PeakMemUseBytes)
 		g_PeakMemUseBytes = Bytes;
 	return Bytes;
+	}
+#elif defined(__FreeBSD__)
+
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#include <unistd.h>
+
+double GetMemUseBytes()
+	{
+	static int initialized = 0;
+	static int mib[4];
+	static size_t len;
+
+	if (!initialized)
+	{
+		mib[0] = CTL_KERN;
+		mib[1] = KERN_PROC;
+		mib[2] = KERN_PROC_PID;
+		mib[3] = getpid();
+		len = sizeof(struct kinfo_proc);
+		initialized = 1;
+	}
+
+	struct kinfo_proc kp;
+	if (sysctl(mib, 4, &kp, &len, NULL, 0) == -1)
+		return 0.0;
+
+	// Resident set size in pages → convert to bytes
+	long page_size = getpagesize();
+	double bytes = (double)kp.ki_rssize * page_size;
+
+	if (bytes > g_PeakMemUseBytes)
+		g_PeakMemUseBytes = bytes;
+
+	return bytes;
+
+	}
+
+double GetPhysMemBytes()
+	{
+	unsigned long physmem = 0;
+
+	size_t len = sizeof(physmem);
+
+	static int mib[2] = { CTL_HW, HW_PHYSMEM };
+	if (sysctl(mib, 2, &physmem, &len, NULL, 0) == -1)
+		return 0.0;
+
+	return (double)physmem;
+
 	}
 
 #elif defined(__MACH__)
