--- cdb/cdbmake.h.orig	2026-11-28 20:59:02 UTC
+++ cdb/cdbmake.h
@@ -1,6 +1,7 @@
 #ifndef CDBMAKE_H
 #define CDBMAKE_H
 
+#include <stddef.h>
 #include "uint32.h"
 
 #define CDBMAKE_HPLIST 1000
@@ -27,10 +28,10 @@ extern uint32 cdbmake_hashadd(uint32 h, unsigned int c
 #define CDBMAKE_HASHSTART ((uint32) 5381)
 extern uint32 cdbmake_hashadd(uint32 h, unsigned int c);
 
-extern int cdbmake_split(struct cdbmake *, char *(*)(unsigned int));
+extern int cdbmake_split(struct cdbmake *, void *(*)(size_t));
 
 void cdbmake_init(struct cdbmake *);
-extern int cdbmake_add(struct cdbmake *, uint32, uint32, char *(*)(unsigned int));
+extern int cdbmake_add(struct cdbmake *, uint32, uint32, void *(*)(size_t));
 extern void cdbmake_pack(unsigned char *buf, uint32 num);
 extern uint32 cdbmake_throw(struct cdbmake *, uint32, int);
 
