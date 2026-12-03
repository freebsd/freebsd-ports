--- Configure.cmake.orig	2025-03-26 16:19:18 UTC
+++ Configure.cmake
@@ -643,7 +643,7 @@ if(SLEEF_ARCH_PPC64 AND NOT SLEEF_DISABLE_VSX)
   string (REPLACE ";" " " CMAKE_REQUIRED_FLAGS "${FLAGS_ENABLE_VSX}")
   CHECK_C_SOURCE_COMPILES("
   #include <altivec.h>
-  #if !defined(__LITTLE_ENDIAN__) && !defined(_AIX)
+  #if !defined(__LITTLE_ENDIAN__) && !defined(_AIX) && !defined(__FreeBSD__)
     #error \"Only VSX(ISA2.07) little-endian mode and AIX is supported \"
   #endif
   int main() {
