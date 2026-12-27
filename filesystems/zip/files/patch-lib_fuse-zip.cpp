--- lib/fuse-zip.cpp.orig	2021-01-31 13:44:39 UTC
+++ lib/fuse-zip.cpp
@@ -35,7 +35,15 @@
 #include <syslog.h>
 #include <sys/types.h>
 #include <sys/statvfs.h>
-#include <sys/xattr.h>
+#if __FreeBSD__
+#   define XATTR_CREATE 1
+#   define XATTR_REPLACE 2
+#   include <errno.h>
+#   undef ENODATA
+#   define ENODATA ENOATTR
+#else
+#   include <sys/xattr.h>
+#endif
 
 #include <cerrno>
 #include <cstring>
