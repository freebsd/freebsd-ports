--- cmake/admDetermineSystem.cmake.orig	2022-09-17 13:59:17 UTC
+++ cmake/admDetermineSystem.cmake
@@ -32,6 +32,7 @@ ENDMACRO (PERFORM_SYSTEM_TEST)
 	ENDIF (NOT ${testSupportedVarName} AND VERBOSE)
 ENDMACRO (PERFORM_SYSTEM_TEST)
 
+INCLUDE(CheckSymbolExists)
 INCLUDE(TestBigEndian)
 
 MESSAGE(STATUS "Checking Compiler support")
@@ -81,15 +82,20 @@ IF(NOT MSVC)
                                         IF(RISCV_SUPPORTED)
                                                 set(ADM_CPU_RISCV 1)
                                                 set(ADM_CPU_RISCV_64 1)
+                                        ELSE (RISCV_SUPPORTED)
+                                                CHECK_SYMBOL_EXISTS(__powerpc64__ "" PPC64_SUPPORTED)
+                                                IF(PPC64_SUPPORTED)
+                                                        set(ADM_CPU_PPC64 1)
+                                                ENDIF(PPC64_SUPPORTED)
                                         endif(RISCV_SUPPORTED)
                                 endif(ARM64_SUPPORTED)
                         ENDIF(ARMEL_SUPPORTED)
 	        ENDIF (X86_32_SUPPORTED)
         ENDIF (X86_64_SUPPORTED)
 
-        IF (NOT ADM_CPU_X86_32 AND NOT ADM_CPU_X86_64 AND NOT ADM_CPU_ARMEL AND NOT ADM_CPU_ARM64 AND NOT ADM_CPU_RISCV AND NOT ADM_CPU_RISCV_64)
+        IF (NOT ADM_CPU_X86_32 AND NOT ADM_CPU_X86_64 AND NOT ADM_CPU_ARMEL AND NOT ADM_CPU_ARM64 AND NOT ADM_CPU_RISCV AND NOT ADM_CPU_RISCV_64 AND NOT ADM_CPU_PPC64)
 	        MESSAGE(FATAL_ERROR "CPU not supported")
-        ENDIF (NOT ADM_CPU_X86_32 AND NOT ADM_CPU_X86_64 AND NOT ADM_CPU_ARMEL AND NOT ADM_CPU_ARM64 AND NOT ADM_CPU_RISCV AND NOT ADM_CPU_RISCV_64)
+        ENDIF (NOT ADM_CPU_X86_32 AND NOT ADM_CPU_X86_64 AND NOT ADM_CPU_ARMEL AND NOT ADM_CPU_ARM64 AND NOT ADM_CPU_RISCV AND NOT ADM_CPU_RISCV_64 AND NOT ADM_CPU_PPC64)
 
         TEST_BIG_ENDIAN(CMAKE_WORDS_BIGENDIAN)
 
