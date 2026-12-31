--- src/xvjpeg.c.orig	2026-02-27 17:44:50 UTC
+++ src/xvjpeg.c
@@ -721,7 +721,7 @@ L2:
         if ((cmy = k - *q++) < 0) { cmy = 0; } *p++ = cmy; /* R */
         if ((cmy = k - *q++) < 0) { cmy = 0; } *p++ = cmy; /* G */
         if ((cmy = k - *q++) < 0) { cmy = 0; } *p++ = cmy; /* B */
-      } while (++q <= pic_end);
+      } while (++q < pic_end);
     }
     pic = realloc(pic,p-pic); /* Release extra storage */
   }
