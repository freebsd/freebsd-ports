--- lrzip_private.h.orig	2026-12-09 05:32:27 UTC
+++ lrzip_private.h
@@ -58,7 +58,7 @@ _Static_assert(sizeof(long) >= 8, "lrzip requires a 64
 #ifdef HAVE_ALLOCA_H
 # include <alloca.h>
 #elif defined __GNUC__
-# define alloca __builtin_alloca
+# include <stdlib.h>
 #elif defined _AIX
 # define alloca __alloca
 #elif defined _MSC_VER
