--- src/lib-charset/test-charset.c.orig	2026-08-26 10:00:29 UTC
+++ src/lib-charset/test-charset.c
@@ -155,6 +155,32 @@ static void test_charset_iconv_utf7_state(void)
 	charset_to_utf8_end(&trans);
 	test_end();
 }
+
+static void test_charset_iconv_utf7_invalid_long_tail(void)
+{
+    struct charset_translation *t;
+    buffer_t *dest = t_buffer_create(128);
+    const unsigned char input[] =
+	"tel: +7 900 123 45 67 extra padding beyond pending buffer limit";
+    size_t src_size = sizeof(input) - 1;
+    enum charset_result ret;
+
+    test_begin("charset utf-7 invalid long tail");
+    if (charset_to_utf8_begin("UTF-7", NULL, &t) < 0) {
+	test_end();
+	return;
+    }
+
+    ret = charset_to_utf8(t, input, &src_size, dest);
+    test_assert_cmp(ret, ==, CHARSET_RET_INVALID_INPUT);
+    test_assert_cmp(src_size, <=, sizeof(input) - 1);
+    test_assert_cmp(sizeof(input) - 1 - src_size, <=,
+	    CHARSET_MAX_PENDING_BUF_SIZE);
+    test_assert(dest->used > 0);
+
+    charset_to_utf8_end(&t);
+    test_end();
+}
 #endif
 
 static int convert(const char *charset, const char *path)
@@ -219,6 +245,7 @@ int main(int argc, char *argv[])
 		test_charset_iconv,
 		test_charset_iconv_crashes,
 		test_charset_iconv_utf7_state,
+		test_charset_iconv_utf7_invalid_long_tail,
 #endif
 		NULL
 	};
