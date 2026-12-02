--- vita3k/mem/src/mem.cpp.orig	2026-11-30 22:57:59 UTC
+++ vita3k/mem/src/mem.cpp
@@ -38,6 +38,7 @@ const char *guest_memory_pool_name = "Guest Memory";
 #else
 #include <csignal>
 #include <sys/mman.h>
+#include <ucontext.h>
 #include <unistd.h>
 #endif
 
@@ -708,6 +709,8 @@ static void signal_handler(int sig, siginfo_t *info, v
 #else
 #ifdef __APPLE__
     const uint64_t err = context->uc_mcontext->__es.__err;
+#elif defined(__FreeBSD__)
+    const uint64_t err = context->uc_mcontext.mc_err;
 #else
     const uint64_t err = context->uc_mcontext.gregs[REG_ERR];
 #endif
