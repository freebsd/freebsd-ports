Zen 4/5 server block resize only for AVX512 kernels, opt-in via OPENBLAS_EPYC_RESIZE.
Backport of upstream a59a5c7605 0302a537b8 a78196c5d7 b364c65579 b687491fdc 8cbfb720f2.

--- kernel/setparam-ref.c.orig	2026-07-16 19:53:40 UTC
+++ kernel/setparam-ref.c
@@ -40,6 +40,7 @@
 #include <stdio.h>
 #include <string.h>
 #include "common.h"
+extern char* gotoblas_corename(void);
 
 #ifdef BUILD_KERNEL
 #include "kernelTS.h"
@@ -2084,19 +2085,22 @@ static void init_parameter(void) {
   TABLE_NAME.xgemm3m_p = TABLE_NAME.qgemm_p;
 #endif
 
+#ifndef NO_AVX512
 {
     int l3_kb = get_l3_size();
     int l2_kb = get_l2_size();
+    int epyc = readenv_atoi("OPENBLAS_EPYC_RESIZE");
     unsigned int eax, ebx, ecx, edx;
     unsigned int cpuid7_eax, cpuid7_ebx, cpuid7_ecx, cpuid7_edx;
+    if (epyc != 0) {
+      cpuid(0, &eax, &ebx, &ecx, &edx);
 
-    cpuid(0, &eax, &ebx, &ecx, &edx);
+      if ((ebx == 0x68747541) && (l3_kb > 0) && (l3_kb % 32768 == 0) && (l2_kb == 1024)) { //Auth AMD
+        if (strcmp(gotoblas_corename(), "Cooperlake") == 0 || strcmp(gotoblas_corename(), "SkylakeX") == 0 || strcmp(gotoblas_corename(), "SapphireRapids") == 0) {
 
-    if ((ebx == 0x68747541) && (l3_kb > 0) && (l3_kb % 32768 == 0) && (l2_kb == 1024)) { //Auth AMD
+          cpuid(7, &cpuid7_eax, &cpuid7_ebx, &cpuid7_ecx, &cpuid7_edx);
         
-        cpuid(7, &cpuid7_eax, &cpuid7_ebx, &cpuid7_ecx, &cpuid7_edx);
-        
-        if (cpuid7_ebx & (1 << 16)) { // avx512 - Zen 4, 5
+          if (cpuid7_ebx & (1 << 16)) { // avx512 - Zen 4, 5
 #if BUILD_SINGLE == 1
             TABLE_NAME.sgemm_p = 384;
             TABLE_NAME.sgemm_q = 512;
@@ -2113,9 +2117,12 @@ static void init_parameter(void) {
             TABLE_NAME.zgemm_p = 176;
             TABLE_NAME.zgemm_q = 256;
 #endif
+          }
         }
+      }
     }
 }
+#endif
 
 #if BUILD_SINGLE == 1
   TABLE_NAME.sgemm_p = ((TABLE_NAME.sgemm_p + SGEMM_DEFAULT_UNROLL_M - 1)/SGEMM_DEFAULT_UNROLL_M) * SGEMM_DEFAULT_UNROLL_M;
