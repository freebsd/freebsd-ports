--- kernel/freebsd/contigmem/contigmem.c.orig	2026-11-26 09:41:13 UTC
+++ kernel/freebsd/contigmem/contigmem.c
@@ -170,7 +170,7 @@ contigmem_load(void)
 		snprintf(description, sizeof(description),
 				"phys addr for buffer %d", i);
 		SYSCTL_ADD_PROC(NULL,
-				&SYSCTL_NODE_CHILDREN(_hw_contigmem, physaddr), OID_AUTO,
+				SYSCTL_STATIC_CHILDREN(_hw_contigmem_physaddr), OID_AUTO,
 				index_string, CTLTYPE_U64 | CTLFLAG_RD,
 				(void *)(uintptr_t)i, 0, contigmem_physaddr, "LU",
 				description);
