--- libflashrom.c.orig	2026-08-27 03:02:36 UTC
+++ libflashrom.c
@@ -468,6 +468,7 @@ bool flashrom_flag_get(const struct flashrom_flashctx 
 	}
 }
 
+#ifdef __FLASHROM_LITTLE_ENDIAN__
 static int compare_region_with_dump(const struct romentry *const a, const struct romentry *const b)
 {
 	if (a->region.start != b->region.start
@@ -513,6 +514,7 @@ int flashrom_layout_compare(const struct flashrom_layo
 
 	return 0;
 }
+#endif
 
 int flashrom_layout_read_from_ifd(struct flashrom_layout **const layout, struct flashctx *const flashctx,
 				  const void *const dump, const size_t len)
