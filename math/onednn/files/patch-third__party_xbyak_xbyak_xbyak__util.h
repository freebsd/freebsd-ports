--- third_party/xbyak/xbyak/xbyak_util.h.orig	2026-12-21 17:59:21 UTC
+++ third_party/xbyak/xbyak/xbyak_util.h
@@ -1579,7 +1579,7 @@ inline bool initCpuTopology(CpuTopology& cpuTopo)
 #undef XBYAK_WINSDK_HAS_RELATIONSHIP_GROUP_AFFINITY
 #undef XBYAK_WINSDK_HAS_EFFICIENCY_CLASS
 #undef XBYAK_WINSDK_HAS_CACHE_RELATIONSHIP_GROUPMASKS
-#elif defined(__linux__) // Linux
+#elif defined(__linux__) || defined(__FreeBSD__) // Linux or FreeBSD
 
 struct WrapFILE {
 	FILE *f;
