Description: Find the system libarchive with find_library('archive'), not
  find_library('libarchive') (which looks for liblibarchive and returns
  None), and do not load None: LoadLibrary(None) returns the main program,
  so load_lib() returned a handle without archive_read_new and
  import extractcode.archive failed unless EXTRACTCODE_LIBARCHIVE_PATH was
  set.
Issue ID: https://github.com/aboutcode-org/extractcode/pull/76 (fixes
  https://github.com/aboutcode-org/extractcode/issues/43)
Changeset: none (31.1.0 and upstream main have the same code)
TODO: Submit upstream; drop once a release includes the fix.

--- src/extractcode/libarchive2.py.orig	2026-05-18 07:33:07 UTC
+++ src/extractcode/libarchive2.py
@@ -80,7 +80,7 @@ EXTRACTCODE_LIBARCHIVE_DLL = "extractcod
 
 EXTRACTCODE_LIBARCHIVE_PATH_ENVVAR = "EXTRACTCODE_LIBARCHIVE_PATH"
 
-_LIBRARY_NAME = "libarchive"
+_LIBRARY_NAME = "archive"
 
 
 def load_lib():
@@ -103,7 +103,8 @@ def load_lib():
     # try the standard locations with find_library
     if not dll_loc:
         libarch_loc = ctypes.util.find_library(_LIBRARY_NAME)
-        libarchive = ctypes.cdll.LoadLibrary(libarch_loc)
+        # LoadLibrary(None) returns the main program, which is truthy
+        libarchive = libarch_loc and ctypes.cdll.LoadLibrary(libarch_loc)
         if libarchive:
             warnings.warn(
                 'Using "libarchive" library found in a system location. '
