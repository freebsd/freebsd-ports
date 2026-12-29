--- src/lib-charset/charset-iconv.c.orig	2026-08-26 10:00:29 UTC
+++ src/lib-charset/charset-iconv.c
@@ -77,8 +77,7 @@ charset_to_utf8_try(struct charset_translation *t,
 		/* set result just to avoid compiler warning */
 		*result = CHARSET_RET_INCOMPLETE_INPUT;
 		ret = FALSE;
-	} else if (errno == EINVAL) {
-		i_assert(srcleft <= CHARSET_MAX_PENDING_BUF_SIZE);
+	} else if (errno == EINVAL && srcleft <= CHARSET_MAX_PENDING_BUF_SIZE) {
 		*result = CHARSET_RET_INCOMPLETE_INPUT;
 	} else {
 		/* should be EILSEQ */
