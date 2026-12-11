--- vita3k/mem/src/mem.cpp.orig	2026-12-10 02:12:22 UTC
+++ vita3k/mem/src/mem.cpp
@@ -39,6 +39,7 @@ const char *guest_memory_pool_name = "Guest Memory";
 #else
 #include <csignal>
 #include <sys/mman.h>
+#include <ucontext.h>
 #include <unistd.h>
 #endif
 
@@ -97,7 +98,12 @@ bool init(MemState &state, const bool use_page_table) 
     // http://man7.org/linux/man-pages/man2/mmap.2.html
     const int prot = PROT_NONE;
     const int flags = MAP_PRIVATE | MAP_ANONYMOUS;
+#ifdef __FreeBSD__
+    // FreeBSD rejects anonymous mappings whose fd is not -1
+    const int fd = -1;
+#else
     const int fd = 0;
+#endif
     const off_t offset = 0;
     // preferred_address is only a hint for mmap, if it can't use it, the kernel will choose itself the address
     state.memory = Memory(static_cast<uint8_t *>(mmap(preferred_address, TOTAL_MEM_SIZE, prot, flags, fd, offset)), delete_memory);
@@ -744,7 +750,13 @@ static void signal_handler(int sig, siginfo_t *info, v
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
@@ -766,6 +778,8 @@ static void signal_handler(int sig, siginfo_t *info, v
 #else
 #ifdef __APPLE__
     const uint64_t err = context->uc_mcontext->__es.__err;
+#elif defined(__FreeBSD__)
+    const uint64_t err = context->uc_mcontext.mc_err;
 #else
     const uint64_t err = context->uc_mcontext.gregs[REG_ERR];
 #endif
