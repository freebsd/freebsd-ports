https://github.com/dotnet/runtime/pull/129968

--- src/runtime/eng/native/configureplatform.cmake.orig	2026-10-22 19:21:32 UTC
+++ src/runtime/eng/native/configureplatform.cmake
@@ -169,6 +169,8 @@ if(CLR_CMAKE_HOST_OS STREQUAL freebsd)
         set(CLR_CMAKE_HOST_UNIX_AMD64 1)
     elseif (CMAKE_SYSTEM_PROCESSOR STREQUAL aarch64 OR CMAKE_SYSTEM_PROCESSOR STREQUAL arm64)
         set(CLR_CMAKE_HOST_UNIX_ARM64 1)
+    elseif (CMAKE_SYSTEM_PROCESSOR STREQUAL ppc64le OR CMAKE_SYSTEM_PROCESSOR STREQUAL powerpc64le)
+        set(CLR_CMAKE_HOST_UNIX_POWERPC64 1)
     else()
         clr_unknown_arch()
     endif()
