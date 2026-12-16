--- autosetup/sqlite-config.tcl.orig	2026-12-14 00:57:07 UTC
+++ autosetup/sqlite-config.tcl
@@ -910,7 +910,7 @@ proc sqlite-handle-soname {} {
   }
   switch -exact -- $soname {
     none - "" { return 0 }
-    legacy    { set soname libsqlite3.so.0 }
+    legacy    { set soname libsqlcipher.so.0 }
     default {
       if {[string match libsqlite3.* $soname]} {
         # use it as-is
@@ -1230,7 +1230,6 @@ proc sqlite-check-line-editing {} {
     # end up finding <editline/readline.h> below, we will use
     # -DHAVE_EDITLINE=1, else we will use -DHAVE_READLINE=1. In either
     # case, we will link against libedit.
-    set failIfNotFound 1
     set libsForReadline {edit}
     set editLibName editline
     set editLibDef HAVE_EDITLINE
