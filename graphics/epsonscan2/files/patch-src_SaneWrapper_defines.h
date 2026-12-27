--- src/SaneWrapper/defines.h.orig	2026-11-13 08:55:16 UTC
+++ src/SaneWrapper/defines.h
@@ -44,20 +44,36 @@ typedef enum {
  */
 #include <stdlib.h>
 
+#undef _assert
 #define _assert(type,condition)                                 \
   if (!(condition))                                             \
   {                                                             \
     exit (EXIT_FAILURE);                                        \
   }
+#ifndef __FreeBSD__
 #define require(condition)      _assert ("require", condition)
 #define promise(condition)      _assert ("promise", condition)
+#else
+#define require(condition) \
+  if (!(condition)) \
+  { \
+    exit (EXIT_FAILURE); \
+  }
+#define promise(condition) \
+  if (!(condition)) \
+  { \
+    exit (EXIT_FAILURE); \
+  }
+#endif
 
 
 /*  "Typed" memory allocation convenience wrappers.
  *  These are meant to make the invocations consistent and take care of
  *  the casting for you.
  */
+#ifndef __FreeBSD__
 #include <alloca.h>
+#endif
 #include <stdlib.h>
 
 #define t_alloca(sz,t)          ((t *) alloca ((sz) * sizeof (t)))
