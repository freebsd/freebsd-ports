--- lib/extraField.cpp.orig	2021-01-31 13:44:39 UTC
+++ lib/extraField.cpp
@@ -21,9 +21,9 @@
 
 #include <sys/stat.h>
 
-#if ! __APPLE__
+#if ! __APPLE__ && ! __FreeBSD__
 #   include <sys/sysmacros.h>
-#endif // !__APPLE__
+#endif // !__APPLE__ && !__FreeBSD__
 
 #include <cassert>
 #include <cstring>
