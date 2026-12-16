--- src/core/libraries/kernel/threads/exception.h.orig	2026-10-30 13:33:25 UTC
+++ src/core/libraries/kernel/threads/exception.h
@@ -10,6 +10,10 @@
 #include <sys/signal.h>
 #endif
 
+#if defined(__FreeBSD__)
+#include <ucontext.h>
+#endif
+
 namespace Core::Loader {
 class SymbolsResolver;
 }
