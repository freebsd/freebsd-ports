--- cmake/BDKBuildSetting.cmake.orig	2025-11-18 14:43:39 UTC
+++ cmake/BDKBuildSetting.cmake
@@ -28,12 +28,8 @@ macro(bdk_set_compilation_options)
     endif()
 
     if(UNIX)
-      set(CMAKE_CXX_FLAGS "-fPIC -fvisibility=default" CACHE STRING "compilation flags for C++" FORCE)
-      set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g3 " CACHE STRING "flags for C++ debug version" FORCE)
-      set(CMAKE_CXX_FLAGS_RELEASE "-O3 -g0 -DNDEBUG" CACHE STRING "flags for C++ release version" FORCE)
-      set(CMAKE_C_FLAGS "-fPIC" CACHE STRING "flags for C" FORCE)
-      set(CMAKE_C_FLAGS_DEBUG "-O0 -g3" CACHE STRING "flags for C debug version" FORCE)
-      set(CMAKE_C_FLAGS_RELEASE "-O3 -g0 -DNDEBUG" CACHE STRING "flags for C release version" FORCE)
+      set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -fvisibility=default" CACHE STRING "compilation flags for C++" FORCE)
+      set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC" CACHE STRING "flags for C" FORCE)
     endif()
 
     set(BDK_SET_COMPILATION_OPTIONS_DONE TRUE CACHE BOOL "Protect to call twices")
