--- cmake/SlangTarget.cmake.orig	2026-10-28 21:13:18 UTC
+++ cmake/SlangTarget.cmake
@@ -677,7 +677,7 @@ function(slang_add_target dir type)
             ${ARGN}
             RUNTIME DESTINATION ${runtime_subdir}
             ${ARGN}
-            PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
+            PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/slang
             ${ARGN}
         )
     endmacro()
