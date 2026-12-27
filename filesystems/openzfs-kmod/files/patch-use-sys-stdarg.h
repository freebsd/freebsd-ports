commit 7a529b6aa4c767c9121b74fe357869d2a5152d78
Author: Brooks Davis <brooks@one-eyed-alien.net>
Date:   Fri Nov 6 11:53:56 2026 +0000

    freebsd: prefer sys/stdarg.h where available
    
    While the type of va_list and implementation of va_*() psuedo functions
    varies (sometimes greatly) by architecture, they will always be defined
    by the compiler in a consistant way that does not require machine
    dependent handling.

diff --git module/os/freebsd/spl/spl_string.c module/os/freebsd/spl/spl_string.c
index 769dc979d..fbfc971f1 100644
--- module/os/freebsd/spl/spl_string.c
+++ module/os/freebsd/spl/spl_string.c
@@ -20,7 +20,12 @@
 #include <sys/param.h>
 #include <sys/string.h>
 #include <sys/kmem.h>
+#if __FreeBSD_version < 1403503 || \
+    (__FreeBSD_version >= 1500000 && __FreeBSD_version < 1500047)
 #include <machine/stdarg.h>
+#else
+#include <sys/stdarg.h>
+#endif
 
 #define	IS_DIGIT(c)	((c) >= '0' && (c) <= '9')
 
