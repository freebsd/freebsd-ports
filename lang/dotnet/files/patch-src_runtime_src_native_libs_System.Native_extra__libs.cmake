https://github.com/dotnet/runtime/pull/139647

--- src/runtime/src/native/libs/System.Native/extra_libs.cmake.orig	2026-06-26 17:46:11 UTC
+++ src/runtime/src/native/libs/System.Native/extra_libs.cmake
@@ -1,11 +1,17 @@
+include(CheckFunctionExists)
 
 macro(append_extra_system_libs NativeLibsExtra)
     if (CLR_CMAKE_TARGET_LINUX AND NOT CLR_CMAKE_TARGET_ANDROID)
         list(APPEND ${NativeLibsExtra} rt)
     elseif (CLR_CMAKE_TARGET_FREEBSD)
         list(APPEND ${NativeLibsExtra} pthread)
-        find_library(INOTIFY_LIBRARY inotify HINTS ${CROSS_ROOTFS}/usr/local/lib)
-        list(APPEND ${NativeLibsExtra} ${INOTIFY_LIBRARY})
+        # FreeBSD 15 and later have inotify in libc. Linking libinotify as
+        # well lets its inotify_rm_watch() preempt the libc one.
+        check_function_exists(inotify_rm_watch HAVE_INOTIFY_IN_LIBC)
+        if (NOT HAVE_INOTIFY_IN_LIBC)
+            find_library(INOTIFY_LIBRARY inotify HINTS ${CROSS_ROOTFS}/usr/local/lib)
+            list(APPEND ${NativeLibsExtra} ${INOTIFY_LIBRARY})
+        endif ()
     elseif (CLR_CMAKE_TARGET_SUNOS)
         list(APPEND ${NativeLibsExtra} socket)
     elseif (CLR_CMAKE_TARGET_HAIKU)
