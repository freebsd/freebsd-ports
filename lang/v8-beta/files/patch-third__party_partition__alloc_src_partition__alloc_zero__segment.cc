--- third_party/partition_alloc/src/partition_alloc/zero_segment.cc.orig	2026-12-23 07:26:28 UTC
+++ third_party/partition_alloc/src/partition_alloc/zero_segment.cc
@@ -16,6 +16,10 @@
 #include "partition_alloc/partition_alloc_base/cxx_wrapper/algorithm.h"
 #include "partition_alloc/partition_alloc_check.h"
 
+#if PA_BUILDFLAG(IS_FREEBSD)
+#include <sys/mman.h>
+#endif  // PA_BUILDFLAG(IS_FREEBSD)
+
 #if PA_BUILDFLAG(IS_ASAN) && PA_CONFIG(HAS_LINUX_KERNEL)
 #include <fcntl.h>
 #include <sanitizer/asan_interface.h>
@@ -46,6 +50,13 @@ bool TryReserveInaccessibleRegion(uintptr_t address, s
 // Releases any relocated mapping and returns false on failure.
 bool TryReserveInaccessibleRegion(uintptr_t address, size_t size) {
   PA_DCHECK(address != 0);
+#if PA_BUILDFLAG(IS_FREEBSD)
+  // With ASLR enabled, FreeBSD does not honor mmap() hints. Reserve the
+  // exact range with a guard mapping instead, which fails (rather than
+  // replacing) if any part of the range is in use.
+  return mmap(reinterpret_cast<void*>(address), size, PROT_NONE,
+              MAP_GUARD | MAP_FIXED | MAP_EXCL, -1, 0) != MAP_FAILED;
+#else
   const uintptr_t allocated_base =
       SystemAllocPages(address, size,
                        PageAccessibilityConfiguration(
@@ -58,6 +69,7 @@ bool TryReserveInaccessibleRegion(uintptr_t address, s
     FreePages(allocated_base, size);
   }
   return false;
+#endif  // PA_BUILDFLAG(IS_FREEBSD)
 }
 
 #if PA_BUILDFLAG(IS_ASAN) && PA_CONFIG(HAS_LINUX_KERNEL)
