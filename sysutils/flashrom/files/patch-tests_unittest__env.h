--- tests/unittest_env.h.orig	2026-12-05 18:29:34 UTC
+++ tests/unittest_env.h
@@ -15,11 +15,11 @@
  * https://api.cmocka.org/group__cmocka__alloc.html
  */
 
-extern void* _test_malloc(const size_t size, const char* file, const int line);
-extern void* _test_realloc(void *ptr, const size_t size, const char* file, const int line);
+extern void* _test_malloc(const size_t size, const char* file, const size_t line);
+extern void* _test_realloc(void *ptr, const size_t size, const char* file, const size_t line);
 extern void* _test_calloc(const size_t number_of_elements, const size_t size,
-                        const char* file, const int line);
-extern void _test_free(void* const ptr, const char* file, const int line);
+                        const char* file, const size_t line);
+extern void _test_free(void* const ptr, const char* file, const size_t line);
 
 #ifdef malloc
 #undef malloc
