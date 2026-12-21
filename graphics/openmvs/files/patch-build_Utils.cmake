--- build/Utils.cmake.orig	2026-01-01 00:00:00 UTC
+++ build/Utils.cmake
@@ -451,6 +451,7 @@
 		endif()
 	endif()
 	if(CLANG AND (CMAKE_CXX_STANDARD EQUAL 11 OR CMAKE_CXX_STANDARD EQUAL 14 OR CMAKE_CXX_STANDARD EQUAL 17 OR CMAKE_CXX_STANDARD EQUAL 20 OR CMAKE_CXX_STANDARD EQUAL 23))
+	set(CMAKE_CXX_STANDARD 17 CACHE STRING "C++ standard" FORCE)
 		set(CMAKE_EXE_LINKER_FLAGS "-stdlib=libc++")
 		add_extra_compiler_option(-stdlib=libc++)
 	endif()
@@ -510,6 +511,7 @@
 		add_extra_compiler_option(-Wno-unused-parameter)
 		add_extra_compiler_option(-Wno-unused-result)
 	  endif()
+	  add_extra_compiler_option(-Wno-missing-template-arg-list-after-template-kw)
 	  add_extra_compiler_option(-fdiagnostics-show-option)
 	  add_extra_compiler_option(-ftemplate-backtrace-limit=0)
 	  
