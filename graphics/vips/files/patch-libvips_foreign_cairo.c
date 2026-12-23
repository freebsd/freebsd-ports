--- libvips/foreign/cairo.c.orig	2026-12-23 00:13:43 UTC
+++ libvips/foreign/cairo.c
@@ -45,7 +45,7 @@ vips__premultiplied_bgra2rgba(guint32 *restrict p, int
 	int x;
 
 	for (x = 0; x < n; x++) {
-		guint32 bgra = GUINT32_FROM_BE(p[x]);
+		guint32 bgra = GUINT32_SWAP_LE_BE(p[x]);
 		guint8 a = bgra & 0xff;
 
 		guint32 rgba;
@@ -100,7 +100,7 @@ vips__rgba2bgra_premultiplied(guint32 *restrict p, int
 			bgra = (b << 24) | (g << 16) | (r << 8) | a;
 		}
 
-		p[x] = GUINT32_TO_BE(bgra);
+		p[x] = GUINT32_SWAP_LE_BE(bgra);
 	}
 }
 
