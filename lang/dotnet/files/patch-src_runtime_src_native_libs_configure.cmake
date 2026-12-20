https://github.com/dotnet/runtime/pull/139647

--- src/runtime/src/native/libs/configure.cmake.orig	2026-06-26 17:46:11 UTC
+++ src/runtime/src/native/libs/configure.cmake
@@ -995,7 +995,10 @@
 
 set (PREVIOUS_CMAKE_REQUIRED_LIBRARIES ${CMAKE_REQUIRED_LIBRARIES})
 if (HAVE_SYS_INOTIFY_H AND CLR_CMAKE_TARGET_FREEBSD)
-    set (CMAKE_REQUIRED_LIBRARIES "-linotify -L${CROSS_ROOTFS}/usr/local/lib")
+    check_function_exists(inotify_rm_watch HAVE_INOTIFY_IN_LIBC)
+    if (NOT HAVE_INOTIFY_IN_LIBC)
+        set (CMAKE_REQUIRED_LIBRARIES "-linotify -L${CROSS_ROOTFS}/usr/local/lib")
+    endif()
 endif()
 
 check_symbol_exists(
