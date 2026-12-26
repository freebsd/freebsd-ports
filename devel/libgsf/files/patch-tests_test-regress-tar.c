--- tests/test-regress-tar.c.orig	2026-12-23 23:13:47 UTC
+++ tests/test-regress-tar.c
@@ -252,7 +252,7 @@ test_real_tar (void)
 		}
 	}
 	cmd = g_strdup_printf
-		("tar --format=gnu -C %s -cf %s small.txt sub/nested.txt %s >/dev/null 2>&1",
+		("gtar --format=gnu -C %s -cf %s small.txt sub/nested.txt %s >/dev/null 2>&1",
 		 dir, archive,
 		 "L012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789");
 	check (system (cmd) == 0, "tar command succeeded");
