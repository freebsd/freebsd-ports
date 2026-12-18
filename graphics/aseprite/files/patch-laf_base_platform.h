--- laf/base/platform.h.orig	2026-09-22 14:14:47 UTC
+++ laf/base/platform.h
@@ -32,6 +32,7 @@ struct Platform {
     x64,     // Windows 64-bit, Mac Intel
     arm64,   // Mac Apple Silicon (M1, M1 Pro), Raspberry Pi?
     riscv64, // Linux RISC-V 64-bit
+    ppc64,
   };
 
   static constexpr OS os =
@@ -49,6 +50,8 @@ struct Platform {
     Arch::arm64
 #elif defined(__riscv) && __riscv_xlen == 64
     Arch::riscv64
+#elif defined(__powerpc64__)
+    Arch::ppc64
 #elif defined(__x86_64__) || defined(_WIN64)
     Arch::x64
 #else
@@ -57,7 +60,8 @@ struct Platform {
     ;
 
   static_assert((arch == Arch::x86 && sizeof(void*) == 4) ||
-                  ((arch == Arch::x64 || arch == Arch::arm64 || arch == Arch::riscv64) &&
+                  ((arch == Arch::x64 || arch == Arch::arm64 || arch == Arch::riscv64 ||
+                    arch == Arch::ppc64) &&
                    sizeof(void*) == 8),
                 "Invalid identification of CPU architecture");
 
