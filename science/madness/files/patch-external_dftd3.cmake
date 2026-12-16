-- Fix finding the installed s-dftd3 package.
-- Its CMake config references OpenMP::OpenMP_Fortran, so ensure that target
-- is defined before importing s-dftd3.

--- external/dftd3.cmake.orig	2026-12-14 21:51:25 UTC
+++ external/dftd3.cmake
@@ -12,34 +12,18 @@ if(ENABLE_DFTD3)
   # the target undefined -- harmless, since FindDFTD3 then picks the library up,
   # but do not go looking for the cause in MADNESS. QUIET does not suppress a
   # message(WARNING) raised inside someone else's config file.
-  find_package(s-dftd3 CONFIG QUIET)
+  #
+  # The FreeBSD package config additionally references OpenMP::OpenMP_Fortran
+  # before any OpenMP Fortran target is defined, so use FindDFTD3 instead.
+  find_package(DFTD3)
 
-  if(NOT TARGET s-dftd3::s-dftd3)
-    find_package(DFTD3)
-  endif()
-
-  # Whether the CONFIG flavour is the one we ended up USING -- the only thing
-  # madness-config.cmake should act on. Recorded explicitly rather than inferred
-  # from s-dftd3_CONFIG being non-empty: measured, find_package leaves that
-  # variable EMPTY when a config file is located but reports NOT FOUND (the
-  # conda-forge 1.5.0 case above), so the inference does hold, but it is a subtle
-  # property of find_package and the consumer config should not silently depend
-  # on a reader knowing it.
-  if(TARGET s-dftd3::s-dftd3)
-    set(MADNESS_DFTD3_VIA_CONFIG ON)
-  endif()
-
   # Set the output variables
-  if(TARGET s-dftd3::s-dftd3 OR DFTD3_FOUND)
+  if(DFTD3_FOUND)
     set(MADNESS_HAS_DFTD3 1)
 
     # Resolve the header to an absolute path so chem/dispersion.cc can #include
     # it without an -I -- see the comment there and in chem/CMakeLists.txt.
-    if(TARGET s-dftd3::s-dftd3)
-      get_target_property(_sdftd3_incdirs s-dftd3::s-dftd3 INTERFACE_INCLUDE_DIRECTORIES)
-    else()
-      set(_sdftd3_incdirs ${DFTD3_INCLUDE_DIRS})
-    endif()
+    set(_sdftd3_incdirs ${DFTD3_INCLUDE_DIRS})
     find_file(DFTD3_HEADER NAMES s-dftd3.h HINTS ${_sdftd3_incdirs})
     mark_as_advanced(DFTD3_HEADER)
     unset(_sdftd3_incdirs)
