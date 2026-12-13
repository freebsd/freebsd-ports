--- LEX/basicParse.l.orig	2026-12-11 21:41:18 UTC
+++ LEX/basicParse.l
@@ -1448,6 +1448,15 @@
 			yyin = fopen( str, "r" );
 		}
 	}
+	// Forces module placement in lib/basic256 instead
+	static const char* const lib_dirs[] = { "/usr/local/lib/basic256/", "/usr/lib/basic256/" };
+	for (int i = 0; i < 2 && !yyin; i++) {
+		char str[512];
+		int pathlen = snprintf(str, sizeof(str), "%s%s", lib_dirs[i], filename);
+		if (pathlen >= 0 && (size_t) pathlen < sizeof(str)) {
+			yyin = fopen( str, "r" );
+		}
+	}
 #ifdef __EMSCRIPTEN__
 	if (!yyin) {
 		// Browser build: there is no executable folder to be next to. Modules/
