Keep signed FreeBSD nice values and handle an empty process query.
Backport of https://github.com/dotnet/runtime/pull/139163 for the 10.0.16 VMR.

--- src/runtime/src/libraries/Common/src/Interop/FreeBSD/Interop.Process.GetProcInfo.cs.orig
+++ src/runtime/src/libraries/Common/src/Interop/FreeBSD/Interop.Process.GetProcInfo.cs
@@ -141,5 +141,5 @@
             private int ki_traceflag;                   /* Kernel trace points */
             private byte ki_stat;                       /* S* process status */
-            public byte ki_nice;                        /* Process "nice" value */
+            public sbyte ki_nice;                       /* Process "nice" value */
             private byte ki_lock;                       /* Process lock (prevent swap) count */
             private byte ki_rqindex;                    /* Run queue index */
@@ -197,5 +197,5 @@
             kinfo_proc* kinfo = (kinfo_proc*)pBuffer;
 
-            Debug.Assert(kinfo->ki_structsize == sizeof(kinfo_proc));
+            Debug.Assert(bytesLength == 0 || kinfo->ki_structsize == sizeof(kinfo_proc));
 
             count = (int)bytesLength / sizeof(kinfo_proc);
