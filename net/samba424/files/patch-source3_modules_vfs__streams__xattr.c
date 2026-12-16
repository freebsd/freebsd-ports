--- source3/modules/vfs_streams_xattr.c.orig	2026-12-01 22:04:37.723928500 +0700
+++ source3/modules/vfs_streams_xattr.c	2026-12-03 10:30:31.471036000 +0700
@@ -22,6 +22,13 @@
  */
 
 #include "includes.h"
+#ifndef ENODATA
+#ifdef ENOATTR
+#define ENODATA ENOATTR
+#else
+#define ENODATA ENOENT
+#endif
+#endif
 #include "smbd/smbd.h"
 #include "system/filesys.h"
 #include "lib/util/tevent_unix.h"
