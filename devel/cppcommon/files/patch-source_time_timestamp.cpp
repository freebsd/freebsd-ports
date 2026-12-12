--- source/time/timestamp.cpp.orig	2026-02-27 14:10:30 UTC
+++ source/time/timestamp.cpp
@@ -231,7 +231,7 @@ uint64_t Timestamp::rdts()
     asm("mftbu %0" : "=r"(tbu0));
     asm("mftb  %0" : "=r"(tbl));
     asm("mftbu %0" : "=r"(tbu1));
-    tbl &= -static_cast<int64>(tbu0 == tbu1);
+    tbl &= -static_cast<int64_t>(tbu0 == tbu1);
     // High 32 bits in tbu1;
     // How 32 bits in tbl (tbu0 is garbage)
     return (tbu1 << 32) | tbl;
