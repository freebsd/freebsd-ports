di->valid.a1, a2, and a3 are defined as 1-bit unsigned int bitfields in
dao/CdrDriver.h, and C++11/17 brace-initialization forbids implicitly
narrowing an unsigned int to bool.

--- dao/cdrdao.cc.orig	2026-12-12 08:56:06 UTC
+++ dao/cdrdao.cc
@@ -1285,9 +1285,9 @@ void Cdrdao::showDiskInfo(DiskInfo *di, int verbose)
             const char *label;
             bool valid;
             const unsigned char *v;
-        } avals[] = {{"A1 values            : ", di->valid.a1, di->a1},
-                     {"A2 values            : ", di->valid.a2, di->a2},
-                     {"A3 values            : ", di->valid.a3, di->a3}};
+        } avals[] = {{"A1 values            : ", static_cast<bool>(di->valid.a1), di->a1},
+                     {"A2 values            : ", static_cast<bool>(di->valid.a2), di->a2},
+                     {"A3 values            : ", static_cast<bool>(di->valid.a3), di->a3}};
 
         for (const auto &a : avals) {
             printf("%s", a.label);
