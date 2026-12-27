--- src/madness/world/worldmem.h.orig	2026-12-14 21:51:25 UTC
+++ src/madness/world/worldmem.h
@@ -51,7 +51,7 @@
 #elif defined(ON_A_MAC)
 #include <malloc/malloc.h>
 #elif defined(X86_32)
-#include <malloc.h>
+#include <stdlib.h>
 #elif defined(X86_64)
 #include <sys/types.h>
 #include <unistd.h>
