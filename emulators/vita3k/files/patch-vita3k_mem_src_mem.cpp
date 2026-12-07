--- vita3k/mem/src/mem.cpp.orig	2026-11-30 22:57:59 UTC
+++ vita3k/mem/src/mem.cpp
@@ -38,6 +38,7 @@ const char *guest_memory_pool_name = "Guest Memory";
 #else
 #include <csignal>
 #include <sys/mman.h>
+#include <ucontext.h>
 #include <unistd.h>
 #endif
 
@@ -686,7 +687,13 @@ static void signal_handler(int sig, siginfo_t *info, v
 #ifdef __aarch64__
 #ifdef __APPLE__
     const uint32_t esr = context->uc_mcontext->__es.__esr;
+#elif defined(__FreeBSD__)
+#ifdef _MC_ESR_VALID
+    const uint32_t esr = context->uc_mcontext.mc_esr;
 #else
+    const uint32_t esr = 0;
+#endif
+#else
     _aarch64_ctx *ctx = reinterpret_cast<_aarch64_ctx *>(context->uc_mcontext.__reserved);
     // get the ESR register
     while (ctx->magic != ESR_MAGIC) {
@@ -708,6 +715,8 @@ static void signal_handler(int sig, siginfo_t *info, v
 #else
 #ifdef __APPLE__
     const uint64_t err = context->uc_mcontext->__es.__err;
+#elif defined(__FreeBSD__)
+    const uint64_t err = context->uc_mcontext.mc_err;
 #else
     const uint64_t err = context->uc_mcontext.gregs[REG_ERR];
 #endif
