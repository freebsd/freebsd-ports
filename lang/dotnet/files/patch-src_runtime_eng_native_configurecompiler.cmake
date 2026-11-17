https://github.com/dotnet/runtime/pull/129968

--- src/runtime/eng/native/configurecompiler.cmake.orig	2026-10-22 19:21:32 UTC
+++ src/runtime/eng/native/configurecompiler.cmake
@@ -440,6 +440,8 @@ if (CLR_CMAKE_HOST_UNIX)
       message("Detected FreeBSD aarch64")
     elseif(CLR_CMAKE_HOST_UNIX_AMD64)
       message("Detected FreeBSD amd64")
+    elseif(CLR_CMAKE_HOST_UNIX_POWERPC64)
+      message("Detected FreeBSD ppc64le")
     else()
       message(FATAL_ERROR "Unsupported FreeBSD architecture")
     endif()
