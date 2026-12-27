--- phar_internal.h.orig	2026-12-15 17:21:45 UTC
+++ phar_internal.h
@@ -15,6 +15,9 @@
   +----------------------------------------------------------------------+
 */
 
+#ifndef PHAR_PHAR_INTERNAL_H
+#define PHAR_PHAR_INTERNAL_H
+
 #ifdef HAVE_CONFIG_H
 #include <config.h>
 #endif
@@ -482,6 +485,7 @@ ZEND_ATTRIBUTE_NONNULL_ARGS(1, 4) int phar_zip_flush(p
 ZEND_ATTRIBUTE_NONNULL_ARGS(1, 4) int phar_zip_flush(phar_archive_data *archive, zend_string *user_stub, bool is_default_stub, char **error);
 
 #ifdef PHAR_MAIN
+
 extern const php_stream_wrapper php_stream_phar_wrapper;
 #else
 extern HashTable cached_phars;
@@ -518,3 +522,4 @@ END_EXTERN_C()
 ZEND_ATTRIBUTE_NONNULL phar_path_check_result phar_path_check(char **p, size_t *len, const char **error);
 
 END_EXTERN_C()
+#endif /* PHAR_PHAR_INTERNAL_H */
