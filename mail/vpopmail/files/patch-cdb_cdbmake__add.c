--- cdb/cdbmake_add.c.orig	2026-11-28 20:59:02 UTC
+++ cdb/cdbmake_add.c
@@ -8,7 +8,7 @@ void cdbmake_init(struct cdbmake *cdbm)
   cdbm->numentries = 0;
 }
 
-int cdbmake_add(struct cdbmake *cdbm, uint32 h, uint32 p, char *(*alloc)(unsigned int))
+int cdbmake_add(struct cdbmake *cdbm, uint32 h, uint32 p, void *(*alloc)(size_t))
 {
   struct cdbmake_hplist *head;
 
@@ -27,7 +27,7 @@ int cdbmake_add(struct cdbmake *cdbm, uint32 h, uint32
   return 1;
 }
 
-int cdbmake_split(struct cdbmake *cdbm, char *(*alloc)(unsigned int))
+int cdbmake_split(struct cdbmake *cdbm, void *(*alloc)(size_t))
 {
   int i;
   uint32 u;
