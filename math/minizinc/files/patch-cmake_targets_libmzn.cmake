-- Prevent network access during build by pointing FetchContent to local
-- vendored sources provided by FreeBSD ports GH_TUPLE.

--- cmake/targets/libmzn.cmake.orig	2026-12-15 15:12:11 UTC
+++ cmake/targets/libmzn.cmake
@@ -158,6 +158,7 @@ if(MZN_USE_MIMALLOC)
   set(MI_BUILD_SHARED OFF CACHE BOOL "" FORCE)
   set(MI_BUILD_TESTS OFF CACHE BOOL "" FORCE)
   FetchContent_Declare(mimalloc
+    SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/_deps/mimalloc-src
     URL https://github.com/microsoft/mimalloc/archive/refs/tags/v3.5.3.tar.gz
     URL_HASH SHA256=3b4a15153a59905995f7070296ed604bb5ccc00cabb8b93446931aff77224d47)
   FetchContent_MakeAvailable(mimalloc)
