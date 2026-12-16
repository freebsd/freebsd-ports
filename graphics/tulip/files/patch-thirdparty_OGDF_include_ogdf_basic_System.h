--- thirdparty/OGDF/include/ogdf/basic/System.h.orig	2026-11-27 08:41:03 UTC
+++ thirdparty/OGDF/include/ogdf/basic/System.h
@@ -36,7 +36,7 @@
 
 #include <cstdint>
 #include <cstdlib>
-#if defined(OGDF_SYSTEM_OSX)
+#if defined(OGDF_SYSTEM_OSX) || defined(__FreeBSD__)
 #	include <stdlib.h>
 #elif defined(OGDF_SYSTEM_UNIX) || defined(__MINGW32__)
 #	include <malloc.h>
@@ -135,7 +135,7 @@ class OGDF_EXPORT System { (public)
 #	else
 		return _aligned_malloc(size, 16);
 #	endif
-#elif defined(OGDF_SYSTEM_OSX)
+#elif defined(OGDF_SYSTEM_OSX) || defined(__FreeBSD__)
 		// malloc returns 16 byte aligned memory on OS X.
 		return malloc(size);
 #else
