--- pharzip.h.orig	2026-12-15 17:21:45 UTC
+++ pharzip.h
@@ -15,6 +15,10 @@
   +----------------------------------------------------------------------+
 */
 
+/* Add missing include guard to avoid multiple inclusion */
+#ifndef PHAR_PHARZIP_H
+#define PHAR_PHARZIP_H
+
 typedef struct _phar_zip_file_header {
 	char signature[4];       /* local file header signature     4 bytes  (0x04034b50) */
 	char zipversion[2];      /* version needed to extract       2 bytes */
@@ -236,3 +240,5 @@ typedef struct _phar_zip_dir_end {
 	char comment_len[2];      /* .ZIP file comment length        2 bytes */
 /* .ZIP file comment       (variable size) */
 } phar_zip_dir_end;
+
+#endif /* PHAR_PHARZIP_H */
