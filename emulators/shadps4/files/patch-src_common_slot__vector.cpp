--- src/common/slot_vector.cpp.orig	2026-10-30 13:33:25 UTC
+++ src/common/slot_vector.cpp
@@ -17,8 +17,11 @@ void* ReserveMemoryPages(std::size_t size) noexcept {
     void* const base = VirtualAlloc(nullptr, size, MEM_RESERVE, PAGE_NOACCESS);
     ASSERT(base);
 #else
-    void* const base =
-        mmap(nullptr, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
+    int map_flags = MAP_PRIVATE | MAP_ANONYMOUS;
+#if !defined(__FreeBSD__)
+    map_flags |= MAP_NORESERVE;
+#endif
+    void* const base = mmap(nullptr, size, PROT_NONE, map_flags, -1, 0);
     ASSERT(base != MAP_FAILED);
 #endif
     return base;
