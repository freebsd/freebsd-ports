This patch is a no-op with sole purpose of verifying that the configure script
have chosen a correct libunwind version. There is a danger that the script
might pick libunwind from base (headers or library).

--- src/runtime/src/coreclr/pal/src/configure.cmake.orig	2026-10-29 14:29:54 UTC
+++ src/runtime/src/coreclr/pal/src/configure.cmake
@@ -635,6 +635,12 @@ check_symbol_exists(unw_get_proc_info_in_range libunwi
 check_symbol_exists(unw_get_accessors libunwind.h HAVE_UNW_GET_ACCESSORS)
 check_symbol_exists(unw_get_proc_info_in_range libunwind.h HAVE_GET_PROC_INFO_IN_RANGE)
 
+if(CLR_CMAKE_TARGET_FREEBSD)
+  if (NOT UNWIND_CONTEXT_IS_UCONTEXT_T OR NOT HAVE_UNW_GET_SAVE_LOC OR NOT HAVE_UNW_GET_ACCESSORS OR NOT HAVE_GET_PROC_INFO_IN_RANGE)
+    message(FATAL_ERROR "libunwind detected wrongly: ${UNWIND_CONTEXT_IS_UCONTEXT_T}, ${HAVE_UNW_GET_SAVE_LOC}, ${HAVE_UNW_GET_ACCESSORS}, ${HAVE_GET_PROC_INFO_IN_RANGE}")
+  endif()
+endif()
+
 check_cxx_source_compiles("
 #include <libunwind.h>
 
