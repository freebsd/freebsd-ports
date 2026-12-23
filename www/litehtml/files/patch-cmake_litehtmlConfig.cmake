--- cmake/litehtmlConfig.cmake.orig	2026-12-22 11:46:04 UTC
+++ cmake/litehtmlConfig.cmake
@@ -1,3 +1,4 @@ include(CMakeFindDependencyMacro)
 include(CMakeFindDependencyMacro)
-find_dependency(gumbo)
+find_dependency(PkgConfig)
+pkg_check_modules(gumbo REQUIRED IMPORTED_TARGET gumbo)
 include(${CMAKE_CURRENT_LIST_DIR}/litehtmlTargets.cmake)
