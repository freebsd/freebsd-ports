--- src/xvorient.c.orig	2026-02-27 17:44:50 UTC
+++ src/xvorient.c
@@ -57,7 +57,7 @@ void reorient_image(PICINFO *pinfo)
 	byte *tmppic;
 	byte *orientpic;
 	int dst_row, dst_col, dst_row_width;
-	int bperpix, pixel_bytes, swap_xy, h, w;
+	int bperpix, pixel_bytes, swap_xy = 0, h, w;
 
 	if (pinfo->orientation == ORIENT_NONE || pinfo->orientation == ORIENT_NORMAL)
 	{
