--- src/core/kernel/vm_map.h.orig	2026-12-23 21:54:27 UTC
+++ src/core/kernel/vm_map.h
@@ -54,6 +54,11 @@ enum class MemoryMapFlags : u32 {
 };
 DECLARE_ENUM_FLAG_OPERATORS(MemoryMapFlags)
 
+// Base sys/mman.h predefines this as a macro. Clear it so the declaration parses.
+#ifdef MAP_ALIGNMENT_SHIFT
+#undef MAP_ALIGNMENT_SHIFT
+#endif
+
 constexpr u32 MAP_ALIGNMENT_SHIFT = 24;
 
 [[nodiscard]] constexpr MemoryMapFlags MapAlignment(u32 alignment_log2) {
