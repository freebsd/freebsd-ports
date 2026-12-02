--- thirdparty/OGDF/cmake/compiler-specifics.cmake.orig	2026-11-27 08:41:03 UTC
+++ thirdparty/OGDF/cmake/compiler-specifics.cmake
@@ -39,17 +39,6 @@ endif()
   endif()
 endif()
 
-# use specified or native arch (ie, activate things like SSE)
-if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND NOT ${CMAKE_SYSTEM_PROCESSOR} MATCHES "^arm")
-  set(OGDF_ARCH "native" CACHE STRING "Target CPU (micro)architecture passed to the compiler via `-march`.")
-  mark_as_advanced(OGDF_ARCH)
-
-  # cannot use add_definitions() here because it does not work with check-sse3.cmake
-  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=${OGDF_ARCH}")
-else()
-  unset(OGDF_ARCH CACHE)
-endif()
-
 # set default warning flags for OGDF and tests
 set(available_default_warning_flags "")
 set(available_default_warning_flags_debug "")
