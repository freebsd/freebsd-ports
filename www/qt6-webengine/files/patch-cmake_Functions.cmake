--- cmake/Functions.cmake.orig	2026-12-08 14:47:39 UTC
+++ cmake/Functions.cmake
@@ -106,7 +106,7 @@ function(add_linker_options target buildDir completeSt
     set_property(TARGET ${cmakeTarget} APPEND PROPERTY STATIC_LIBRARY_OPTIONS
         "$<$<CONFIG:${config}>:@${objects_rsp}>"
     )
-    if(LINUX OR ANDROID OR OHOS)
+    if(LINUX OR ANDROID OR OHOS OR FREEBSD)
          get_gn_arch(cpu ${TEST_architecture_arch})
 
          #QTBUG-145054#
@@ -510,6 +510,20 @@ function(add_gn_build_artifacts_to_target)
             set_property(TARGET ${arg_CMAKE_TARGET} APPEND PROPERTY LINK_DEPENDS
                 "$<$<CONFIG:${config}>:${arg_BUILDDIR}/${config}/${arch}/${arg_NINJA_STAMP}>"
             )
+            # For some reason when the build of QtWebEngine's "convert_dict" is
+            # completed the "convert_dict.stamp" isn't created.
+            #
+            # Work around this issue by creating "convert_dict.stamp" manually.
+            if(${arg_NINJA_TARGET} STREQUAL "convert_dict")
+                add_custom_command(
+                    POST_BUILD
+                    COMMENT "Add workaround for missing ${arg_NINJA_TARGET}.stamp file after build"
+                    COMMAND ${CMAKE_COMMAND} -E touch ${buildDir}/${config}/${arch}/${arg_NINJA_TARGET}.stamp
+                    TARGET ${target}
+                    DEPENDS run_${module}_NinjaDone
+                    USES_TERMINAL
+            )
+            endif()
             if(APPLE)
                 if(QT_IS_MACOS_UNIVERSAL AND QT_FEATURE_shared)
                     # For universal macOS builds we create (merge) per-arch intermediate archives
